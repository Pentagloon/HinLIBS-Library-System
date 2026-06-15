QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    AccountService.cpp \
    RepoManager.cpp \
    accountitemui.cpp \
    accountwindow.cpp \
    Catalogue.cpp \
    additem.cpp \
    catalogueitemui.cpp \
    checkOutService.cpp \
    LoanRepo.cpp \
    holditemui.cpp \
    loginui.cpp \
    main.cpp \
    mainwindow.cpp \
    ReturnService.cpp \
    UserRepo.cpp \
    HoldRepo.cpp \
    HoldService.cpp \
    DBManager.cpp 

HEADERS += \
    AccountService.h \
    RepoManager.h \
    accountitemui.h \
    accountwindow.h \
    Catalogue.h \
    additem.h \
    catalogueitemui.h \
    checkOutService.h \
    Loan.h \
    LoanRepo.h \
    holditemui.h \
    loginui.h \
    mainwindow.h \
    ObjectDefs.h \
    ReturnService.h \
    timeUtils.h \
    UserDefs.h \
    UserRepo.h \
    Hold.h \
    HoldRepo.h \
    HoldService.h \
    DBManager.h

FORMS += \
    accountitemui.ui \
    accountwindow.ui \
    additem.ui \
    catalogueitemui.ui \
    holditemui.ui \
    loginui.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
RESOURCES += \
    data.qrc
