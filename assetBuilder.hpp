#include <QImage>
#include <QObject>
#include <QQmlParserStatus>
#include <qqmlintegration.h>
#include <intrin.h>
#include <qtypes.h>
#include <QMap>
#include <QPoint>


class assetBuilder : public QObject{
    Q_OBJECT
    QML_NAMED_ELEMENT(AssetBuilder)


public:


protected:


private:
    void compileImage(QPoint& size);
    QImage* m_baseAsset =  new QImage();
    QMap<QPoint, QImage*> m_compiledSizes;

};