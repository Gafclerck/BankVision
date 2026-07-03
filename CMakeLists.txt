cmake_minimum_required(VERSION 3.16)
project(BankVision VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core Sql PrintSupport)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core Sql PrintSupport)

set(MODELES
    models/Client.h
    models/Client.cpp
    models/CompteBancaire.h
    models/CompteBancaire.cpp
    models/Transaction.h
    models/Transaction.cpp
)

set(DATA
    data/DataManager.h
    data/DataManager.cpp
)

set(CONTROLLERS
    controllers/AuthController.h
    controllers/AuthController.cpp
    controllers/CompteController.h
    controllers/CompteController.cpp
    controllers/OperationController.h
    controllers/OperationController.cpp
    controllers/StatController.h
    controllers/StatController.cpp
    controllers/AdminController.h
    controllers/AdminController.cpp
)

set(VIEWS
    views/FenetreConnexion.h
    views/FenetreConnexion.cpp
    views/FenetreTableauBord.h
    views/FenetreTableauBord.cpp
    views/FenetreStatistiques.h
    views/FenetreStatistiques.cpp
    views/DialogueCreerCompte.h
    views/DialogueCreerCompte.cpp
    views/PageOperations.h
    views/PageOperations.cpp
    views/FenetreAdmin.h
    views/FenetreAdmin.cpp
    views/widgets/GraphiqueSolde.h
    views/widgets/GraphiqueSolde.cpp
    views/widgets/CamembertDepenses.h
    views/widgets/CamembertDepenses.cpp
    views/widgets/HistogrammeRecettesDepenses.h
    views/widgets/HistogrammeRecettesDepenses.cpp
    views/widgets/IndicateurSolde.h
    views/widgets/IndicateurSolde.cpp
    views/widgets/CarteCompte.h
    views/widgets/CarteCompte.cpp
)

qt_add_executable(BankVision
    MANUAL_FINALIZATION
    main.cpp
    resources.qrc
    ${MODELES}
    ${DATA}
    ${CONTROLLERS}
    ${VIEWS}
)

target_link_libraries(BankVision PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::PrintSupport
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(BankVision)
endif()