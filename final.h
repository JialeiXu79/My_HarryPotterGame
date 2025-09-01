#ifndef FINAL_H
#define FINAL_H

#include <QMainWindow>

class Final : public QMainWindow
{
    Q_OBJECT
public:
    //explicit Final(QWidget *parent = nullptr);
    Final();
    void paintEvent(QPaintEvent *);

signals:
    void chooseSceneBack();

public slots:
};

#endif // FINAL_H
