#ifndef LEVELSCENE_H
#define LEVELSCENE_H
#include <QObject>
#include <QVector>
#include <QMap>

class LevelScene : public QObject
{
    Q_OBJECT
public:
    explicit LevelScene(QObject *parent = nullptr);

    QMap<int, int>mData;  //第一个int为关卡

signals:

public slots:
};

#endif // LEVELSCENE_H
