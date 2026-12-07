#pragma once
#ifndef UTILS_H
#define UTILS_H

#include <QtQml/qqml.h>
#include <QtCore/QFileInfo>
#include <QtCore/QUrl>
#include <QDir>
#include <qcoreapplication.h>
// #include <qsettings.h>
#include <QRegularExpression>
#include <Windows.h>

// C-Style funcs:
inline wchar_t* m_getRawRootPath(int& lastChar){
    wchar_t* pathArr= new wchar_t[MAX_PATH];
    int idx = 0;
    GetModuleFileNameW(NULL, pathArr, MAX_PATH);
    for(int i = 3; i <=259; i++){
        if(pathArr[i] == L'\\'){idx = i;}
    }
    ZeroMemory((pathArr + idx + 1), MAX_PATH - idx - 1);
    lastChar = idx+1;
    return pathArr;
}


class INIConfig{
    Q_GADGET
    // Q_OBJECT
    // QML_ELEMENT
public:
    // explicit INIConfig(QObject* parent = nullptr){}
    Q_INVOKABLE void setIniPath(QString str, const bool isRelative = false){
        qDebug()<<"SETINIPATH CALLED!";
        if( (str.length() > MAX_PATH) || (str.isEmpty() || str.isNull()) )return;
        if(isRelative == false){
            memcpy(m_iniPath, str.data(), str.length()* sizeof(wchar_t));
        }else{
            wchar_t* deep_copy = new wchar_t[MAX_PATH];
            memcpy(deep_copy, m_iniPath, MAX_PATH * sizeof(wchar_t));
            QString* temp = new QString(deep_copy);
            if(str[0] == '\\' )str.remove( 0, 1);
            void* src = static_cast<void*>(m_iniPath + temp->lastIndexOf(L'\\')+1);
            memcpy(src, str.data(), str.length() * sizeof(wchar_t));

            delete[]deep_copy;
            delete temp;
            // qDebug()<< "PATH: "<<QString(m_iniPath).nullTerminated();
        }

    }

    Q_INVOKABLE QString* readKey(const QString& section, const QString& keyName, const QString& errorVal = "NULL", const long bufSize=15){
        if(bufSize < 1)return new QString();
        wchar_t* section_arr = new wchar_t[section.length()];
        wchar_t* key_arr = new wchar_t[keyName.length()];
        wchar_t* err_arr = new wchar_t[errorVal.length()];
        section.toWCharArray(section_arr);
        keyName.toWCharArray(key_arr);
        keyName.toWCharArray(err_arr);
        wchar_t* dat_arr = new wchar_t[bufSize];

        GetPrivateProfileString(section_arr, key_arr, err_arr, dat_arr, bufSize, m_iniPath);
        delete[] section_arr;
        delete[] key_arr;
        delete[] err_arr;

        return new QString(dat_arr);
    }


private:
    int m_lastIDX = 0;
    wchar_t* m_iniPath = m_getRawRootPath(m_lastIDX);

};


class Q_Searcher : public QObject{
    Q_OBJECT
    QML_ELEMENT
    QML_NAMED_ELEMENT(SearchEngineHelper)
    // QML_SINGLETON
    Q_PROPERTY(qint64 searchEngine READ searchEngine WRITE setSearchEngine NOTIFY searchEngineChanged FINAL)
public:

    enum DefaultSearchEngines{ // kept merely for convenience purposes.
        Google=0,
        DuckDuckGo=1,
        StartPage=2,
        Brave = 3
    };
    Q_ENUM(DefaultSearchEngines)

    // consider the following regex expression:
    // (http(s)?:\/\/.)?(www\.)?[-a-zA-Z0-9@:%._\+~#=]{2,256}\.[a-z]{2,6}\b([-a-zA-Z0-9@:%_\+.~#?&//=]*)
    // found on: https://regexr.com/3e6m0
    // had to modify it to: (http(s)?:\/\/.)?(www\.)?[-a-zA-Z0-9@:%._\+~#=]{2,256}\.[a-z]{2,6}\b([-a-zA-Z0-9@:%_\+.~#?&\/\/=]*) for it to work.

    Q_INVOKABLE qint64 searchEngine() const {return m_searchProvider;}

    Q_INVOKABLE void setSearchEngine(qint64 newEngine) {
        if (m_searchProvider == newEngine || newEngine >= m_registeredEngineURLs.length()) return;
        if(newEngine <0)return;
        m_searchProvider = newEngine;
        emit searchEngineChanged();
    }
    Q_SIGNAL void searchEngineChanged( );

    Q_INVOKABLE qint64 registerEngine(const QString& url){
        // returns index of already-registered engine, if you accidentally register a duplicate one.
        qint64 engineIDX = 0;
        engineIDX = m_registeredEngineURLs.indexOf(url);
        if( engineIDX ==-1){
            m_registeredEngineURLs.append(url);
            return m_registeredEngineURLs.length() -1;}
        else{return engineIDX;}
    }
    Q_INVOKABLE QUrl getURL(const QString& userInput){ // passing a null or empty string returns the base URL of the search engine
        const QString tempstr = m_registeredEngineURLs[m_searchProvider];
        if(userInput.isEmpty() || userInput.isNull()) return m_https + (tempstr.left(tempstr.indexOf("/")));
        QUrl returnURL;
        QFileInfo file(userInput);
        QRegularExpression _regex = QRegularExpression( R"((http(s)?:\/\/.)?(www\.)?[-a-zA-Z0-9@:%._\+~#=]{2,256}\.[a-z]{2,6}\b([-a-zA-Z0-9@:%_\+.~#?&\/\/=]*))" );
        if( _regex.match(userInput).hasMatch() == false ){ returnURL = m_https + tempstr + userInput;}
        else if( file.exists() ){ returnURL = "file:///" + file.absoluteFilePath(); }
        else { returnURL = QUrl::fromUserInput(userInput);}
        return returnURL;
    }
    // signals:
private:
    const QString m_https = "https://";
    QList <QString> m_registeredEngineURLs{
        "www.google.com/search?q=",
        "duckduckgo.com/?q=",
        "www.startpage.com/do/search?q=",
        "search.brave.com/search?q="
    };
    qint64 m_searchProvider = 1;
    // I could use a hashtable instead? How about I do?
};


class Q_FileHelper : public QObject{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
public:
    static Q_INVOKABLE bool isAbsolute(const QString &path){
        QDir testPath = path;
        return testPath.isAbsolute();
    }
    static Q_INVOKABLE QUrl getLocalResource(const QString &path, bool useFileURIScheme = false){
        const QString fileSchemePrefix = "file:///";
        QString absolutePath = QCoreApplication::applicationDirPath( );

        // qDebug() << "BREAKPOINT " + path;

        if(useFileURIScheme == true){absolutePath.prepend (fileSchemePrefix);}
        if( path.startsWith("/") == false ) {
            absolutePath.append( "/" ); // Ensuring proper formatting
        }absolutePath+= path.simplified(); // No spaces, sorry!
        return (QUrl)absolutePath;
    }
    static Q_INVOKABLE void mkFolder(const QString &pathName, const QString &dir = QCoreApplication::applicationDirPath()){
        QDir startDir = dir;
        startDir.mkpath(pathName);
    }
    //consider making an RM-DIR func.
    // RM-File too,
    // Rename too.

    static Q_INVOKABLE void mkFile(const QString &fileName,const QString &path = QCoreApplication::applicationDirPath() ,const QString &initData_text = ""){
        QString evalPath = path + fileName;
        // Use a bool-func to check if it is an absolute-path
        // If not, and if it is a local resource, make it an absolute path
        if( isAbsolute(evalPath) == false){
            evalPath = getLocalResource(evalPath).toString();
        }
        QFile newFile(evalPath);
        // You can do this part a lot better...

        if ( !initData_text.isEmpty() ){
            if( newFile.open(QIODevice::WriteOnly | QIODevice::Text) ){
                QTextStream writeHandler(&newFile);
                writeHandler<< initData_text;
                newFile.close();
            }
        }
    }


    static Q_INVOKABLE QString readLines_String(const QString &path_name, const qint64 &lineCount = -1,const bool &simplifyOutput = true, const QString &separatorString = "", const bool &prependSeparator = true, const QString &verbatimFlagString = "", const bool &forceSeparatorOnVerbatimStrings = false){
        // If the lineCount is less than 0, it will simply read forever.
        QString out_str = "";
        QFile fileToRead(path_name);
        bool useSeparator = !separatorString.isEmpty();
        bool verbatim_FLAG = false;
        bool verbatimFlagIsEmpty = verbatimFlagString.isEmpty();
        qint64 priv_line_count = 0;
        if(lineCount < 0){priv_line_count = LLONG_MAX;}
        else{priv_line_count = lineCount;}

        if(lineCount == 0 ||  path_name.isEmpty() ) return ""; // No empty strings!
        if( fileToRead.open(QIODevice::ReadOnly | QIODevice::Text) ){
            QTextStream readHandler(&fileToRead);
            for(qint64 i = 0; i < priv_line_count; i++){
                QString currentLine = readHandler.readLine();
                if( currentLine.isNull() ){ break; } // stop on End-Of-File
                else {
                    if( (currentLine == verbatimFlagString) && (verbatimFlagIsEmpty == false) ){verbatim_FLAG = true;qDebug() << "Verbatim flag set!"; continue;}

                    currentLine = { (simplifyOutput == true && verbatim_FLAG == false)? currentLine.simplified() : currentLine};

                    if( currentLine.isEmpty() ) continue; // skip empty lines

                    if(  useSeparator == true && verbatim_FLAG == true && forceSeparatorOnVerbatimStrings == false ){
                        out_str.append(currentLine);}
                    else if( (verbatim_FLAG == false && useSeparator == true) || (verbatim_FLAG == true && forceSeparatorOnVerbatimStrings == true && useSeparator == true)){
                        if(prependSeparator == true){currentLine.prepend(separatorString);}
                        else{currentLine.append(separatorString);}
                        out_str.append(currentLine);
                    }
                }

            } // INTERNAL LOOP
        } // IF file opens
        if( fileToRead.isOpen() ) fileToRead.close();
        return out_str;
    }

    //Consider adding tools to make files and paths...
    // void mkPath(Const QString &pathName)
    // void mkFile(Const QString &fileName)
    // void writeFile(Const QString &fileName,Const QString &data, fileMode [unknown] )
    // QString readFile(Const QInt16&lines)
    // void createResourceLocal(Const QString &relativePath, Const QString &name, Const QString &initData [can be null] );
    // void createResourceAbsolute(Const QString &absolutePath, Const QString &name, Const QString &initData [can be null] );
};

#include <QRect>

class Q_PixelsHelper : public QObject{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
public:

    Q_INVOKABLE static QRect strToRect(const QString &dataStr){
        QRect evaluatedRect;
        QString internalData = dataStr.toLower().simplified().remove('.').remove('-').remove('|').remove('[').remove(']'); //stripping spacing characters.
        // 55.30 becomes 5530, deal with it.
        internalData.replace('x', ','); //Allows usage of both 'x' and ',' for delimiters...

        QStringList list = internalData.split(',');
        while( (list.length() > 4)  ){ list.removeLast();}
        evaluatedRect.setX( list[0].toInt() );
        evaluatedRect.setY( list[1].toInt() );
        evaluatedRect.setWidth( list[2].toInt() );
        evaluatedRect.setHeight( list[3].toInt() ) ;
        return evaluatedRect;
    }
};

#endif // UTILS_H
