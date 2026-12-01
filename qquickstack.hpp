// Some string and byte-array values are stored as their lowercase selves, for convenience.
// This component has caused me a great deal of headache...
#pragma once

#include "intrin.h"
#include "utils.hpp"
#include <qqml.h>
#include <QQuickItem>
#include <QObject>
#include <QPointer>
#include <QList>
#include <QProperty>
#include <QQmlProperty>
#include <QHash>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQmlContext>
#include <QVariantMap>
#include <QDebug>
#include <qquickwindow.h>
#include <qshortcut.h>
#include <QMap>
// #include "qvariant.h"

class QQuickStack : public QQuickItem{
    Q_OBJECT
    QML_NAMED_ELEMENT(StackWidget)
    Q_PROPERTY(QQuickItem* currentTab READ getCurrentTab NOTIFY currentTabChanged FINAL)
    Q_PROPERTY(qint64 currentIndex READ getCurrentIndex WRITE switchToIndex NOTIFY currentIndexChanged FINAL)
public:

    //Return value can only be used to check if the method was called (and therefore exists).
    Q_INVOKABLE bool invokeNamedFunctionOnCurrentTab(const QByteArray& name){
        return QMetaObject::invokeMethod(getCurrentTab(), name);
    }

    Q_INVOKABLE void removeCacheItem(const QString& item){
        qint64 idx = m_defaultCacheItems.indexOf(item);
        if(idx != -1)m_defaultCacheItems.removeAt(idx);
    }

    Q_INVOKABLE void addCacheItem(const QString& item){
        if(m_defaultCacheItems.contains(item) == false)m_defaultCacheItems.append(item); }

    // returns errorValue if read was unsuccessful
    Q_INVOKABLE QVariant readPropertyCache(const QString& propertyName, const QVariant& errorValue = false ){
        QQmlProperty prop = m_propertyCacheTable.value(propertyName);
        return prop.isValid()? prop.read() : errorValue;
    }

    // returns true if cache write was valid and successful, otherwise returns false.
    Q_INVOKABLE bool writePropertyCache(const QString& propertyName, const QVariant& data = QVariant(), const bool insertIfMissing = false){
        QQmlProperty prop = m_propertyCacheTable.value(propertyName);
        if( prop.isValid() == false ){
            if(insertIfMissing == true){
                QQmlProperty newProp(getCurrentTab(), propertyName);
                if(newProp.isValid() == true)m_propertyCacheTable.insert(propertyName, newProp);
                return true;
            }else
                if(insertIfMissing == false) return false;
        }
        prop.write(data);
        return true;
    }

    Q_INVOKABLE void rebuildPropertyCache(){
        this -> m_propertyCacheTable.clear();
        for( const QString item : m_defaultCacheItems ){
            QQmlProperty prop(getCurrentTab(), item);
            if( prop.isValid() == true )m_propertyCacheTable.insert(item, prop);
        }
    }

    Q_INVOKABLE qint64 getCurrentIndex()const{return m_currentIndex;}
    Q_INVOKABLE void switchToIndex(qint64 idx){
        if(childItems().size() == 0) return; // if there are no children, why switch tabs at all?
        if(idx >= childItems().size())return;

        if(idx < 0) {idx = childItems().size() -1;} //wrap-around
        m_currentIndex = idx;
        this->ensureCorrectVisibility();

        emit this ->currentTabChanged();
        emit this -> currentIndexChanged(); // Note to self, do NOT connect a functor to BOTH the CurrentTabChanged and CurrentIndexChanged signals.
    }

    Q_INVOKABLE void deleteTab( qint64 idx){
        if( ( idx <0 || idx >= childItems().size() ) || childItems().size() <= 1){return;}
        childItems().at(idx)->deleteLater();
        switchToIndex(getCurrentIndex() -1); // switches to previous tab. Maybe I should make a convenience function to jump between tab indexes?
    }

    Q_INVOKABLE QQuickItem* getCurrentTab()const{
        return childItems().isEmpty()? nullptr : childItems().at( m_currentIndex );
    }

    Q_INVOKABLE void ensureCorrectVisibility(){
        QQuickItem* currentChild = getCurrentTab();
        if(currentChild == nullptr) return;
        for(int i = 0; i < childItems().size(); i++){
            if(this -> childItems().at(i) != currentChild){ this ->childItems().at(i) -> setVisible(false); }
        }
        if(currentChild -> isVisible() == false)currentChild -> setVisible(true);
        if( childItems().at(getCurrentIndex()) ->size() != this ->size() ) childItems().at(m_currentIndex)->setSize(this->size());
        if(currentChild ->hasActiveFocus() == false) currentChild ->forceActiveFocus();
    }

    Q_INVOKABLE void registerComponent( const QByteArray& src, const QByteArray& nickname = ""){
        if(m_componentTable.contains(nickname))return;
        QPointer<QQmlComponent> ptr = new QQmlComponent(
            qmlEngine(this)
            , src
            , QQmlComponent::CompilationMode::PreferSynchronous);
        m_componentTable.insertOrAssign({(nickname.isNull() || nickname.isEmpty()) ? src : nickname.toLower()}, ptr);
        qDebug()<<"COMPONENT: "<<ptr.data();
    }

    Q_INVOKABLE void createObject(const QByteArray& nickname, bool focusOnCreation = true, const QVariantMap& properties = QVariantMap()){
        if( m_componentTable[nickname].data()->isReady() == true){
            qDebug()<<"READY!";
            QQuickItem* obj =  qobject_cast<QQuickItem*>(m_componentTable[nickname]->createWithInitialProperties(properties));
            obj->setParentItem(this);
            switchToIndex(-1);
            qDebug()<<"CREATED: " <<obj << "THIS: " << this;
            return;
        }
    }

    QQuickStack(QQuickItem* parent = nullptr){
        setFlag(ItemIsFocusScope);
        setFocus(true);
        QObject::connect(this, &QQuickItem::heightChanged, [&](){
            QQuickItem* tab = getCurrentTab();
            if(tab != nullptr)tab->setHeight( this->height() );
        });
        QObject::connect(this, &QQuickItem::widthChanged, [&](){
            QQuickItem* tab = getCurrentTab();
            if(tab != nullptr)tab->setWidth( this->width() );
        });

        QObject::connect(this, &QQuickItem::visibleChildrenChanged, this,
                         [&](){  this -> ensureCorrectVisibility(); } );
        QObject::connect(this, &QQuickStack::currentTabChanged, this,[&](){ this -> rebuildPropertyCache(); });

        // m_registerShortuct("reloadbinding", new QShortcut((Qt::CTRL|Qt::Key_R),(QObject*)window(),(QObject*)window(),[this](){invokeNamedFunctionOnCurrentTab("reload"); m_GC();}));
    }

signals:
    void currentIndexChanged();
    void currentTabChanged();
protected:

    void classBegin()override{ // may or may not be useful later? :/
        qDebug()<<"classBegin overridden, wnd: " << this->window();

    }

    void componentComplete()override{
                m_registerShortuct("reloadbinding", new QShortcut((Qt::CTRL|Qt::Key_R),(QObject*)window(),(QObject*)window(),[this](){invokeNamedFunctionOnCurrentTab("reload"); m_GC();}));
        m_registerShortuct("cachelessreload", new QShortcut((Qt::CTRL|Qt::SHIFT|Qt::Key_R), (QObject*)window(),(QObject*)window(), [&](){invokeNamedFunctionOnCurrentTab("reloadAndBypassCache");m_GC();}));
        m_registerShortuct("jmptab1", new QShortcut(Qt::CTRL  | Qt::Key_1, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(0); m_GC();}));
        m_registerShortuct("jmptab2", new QShortcut(Qt::CTRL | Qt::Key_2, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(1); m_GC();}));
        m_registerShortuct("jmptab3", new QShortcut(Qt::CTRL | Qt::Key_3, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(2); m_GC();}));
        m_registerShortuct("jmptab4", new QShortcut(Qt::CTRL | Qt::Key_4, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(3); m_GC();}));
        m_registerShortuct("jmptab5", new QShortcut(Qt::CTRL | Qt::Key_5, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(4); m_GC();}));
        m_registerShortuct("jmptab6", new QShortcut(Qt::CTRL | Qt::Key_6, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(5); m_GC();}));
        m_registerShortuct("jmptab7", new QShortcut(Qt::CTRL | Qt::Key_7, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(6); m_GC();}));
        m_registerShortuct("jmptab8", new QShortcut(Qt::CTRL | Qt::Key_8, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(7); m_GC();}));
        m_registerShortuct("jmptab9", new QShortcut(Qt::CTRL | Qt::Key_9, (QObject*)window(),(QObject*)window(), [&](){switchToIndex(8); m_GC();}));

        m_searchHandlerRef = parentItem()->findChild<Q_Searcher*>("searchHandler", Qt::FindChildOption::FindDirectChildrenOnly);
        if(m_searchHandlerRef != nullptr){
            registerComponent("WebTab.qml", "webtab");
            QMap<QString, QVariant>* tempMap = new QMap<QString, QVariant>();
            tempMap->insert("url", m_searchHandlerRef->getURL(""));
            createObject("webtab", true, QVariantMap(*tempMap));
            tempMap->detach();
            delete tempMap;
        } // perhaps a defaultTabType should be specified in an INI file?


    }

private:
    void m_registerShortuct(const QByteArray& name, QShortcut* shortcut, const bool reassign = false){
        // if( (m_shortcutTable.contains(name) == true) && (reassign == false) )return;
        m_shortcutTable.insert(name.toLower(), shortcut);
    }
    inline void m_GC()noexcept{
        if(isComponentComplete() == false)return;
        qmlEngine(this) ->collectGarbage();
    }

    QHash< QByteArray , QPointer<QQmlComponent> > m_componentTable;
    QHash<QString, QQmlProperty> m_propertyCacheTable;
    qint64 m_currentIndex = 0;
    QList<QString> m_defaultCacheItems{"url", "loadProgress"};
    QHash<QByteArray,QPointer<QShortcut>> m_shortcutTable; // init in constructor
    QPointer<Q_Searcher> m_searchHandlerRef = nullptr;
};
