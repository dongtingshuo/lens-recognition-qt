#ifndef TOUPCAMHANDLER_H
#define TOUPCAMHANDLER_H

#include "toupcam.h"
#include <QObject>
#include <QImage>
#include <QLabel>

class ToupCamHandler : public QObject
{
    Q_OBJECT

public:
    explicit ToupCamHandler(QLabel *videoLabel, QObject *parent = nullptr);
    ~ToupCamHandler();

    void initializeCamera();
    void releaseCamera();
    void setFocus(int focusValue);
    void start();
    void pause();

private:
    HToupcam camera;
    QLabel *videoLabel;
    bool isPaused;

    void onImageEvent();

    static void __stdcall ImageCallback(unsigned nEvent, void* pCallbackCtx);
};

#endif // TOUPCAMHANDLER_H
