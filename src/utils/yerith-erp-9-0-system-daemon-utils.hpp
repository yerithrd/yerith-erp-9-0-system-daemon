/*
 * yerith-erp-9-0-system-daemon-utils.hpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#ifndef SRC_YERITH_UTILS_HPP_
#define SRC_YERITH_UTILS_HPP_


#include "src/utils/yerith-erp-sqltable-model.hpp"

//DBUS
#include "src/dbus/YERITH_RUNTIME_VERIFIER.hpp"


#include <QtCore/QRegExp>
#include <QtCore/QCryptographicHash>
#include <QtCore/QLocale>
#include <QtCore/QDate>
#include <QtCore/QDir>

#include <QtGui/QColor>
#include <QtGui/QPalette>
#include <QtGui/QStandardItemModel>
#include <QtWidgets/QComboBox>
#include <QtGui/QIntValidator>
#include <QtGui/QDoubleValidator>
#include <QtWidgets/QTableWidget>

#include <QtSql/QSqlTableModel>

class YERITH_ERP_SYSTEM_DAEMON_LOGGER;

class QSqlTableModel;
class QStandardItemModel;
class QTableWidget;
class QString;
class QWidget;
class QMainWindow;
class QLabel;
class QComboBox;
class QRegExp;
class QLocale;
class QProcess;

class YerenWindows;
class YerenLineEdit;
class YerithSqlTableModel;


class YERITH_RUNTIME_VERIFIER;


class YerothERPAlertUtils : public QObject
{
	Q_OBJECT

public:

	inline YerothERPAlertUtils()
    {
    }

    inline virtual ~YerothERPAlertUtils()
    {
    }

    static bool UPDATE_LIGNE_BUDGETAIRE(double  amount_to_update_Remove_OR_Add,
                                        bool    toRemove,
                                        QString intitule_de_la_ligne_budgetaire);

    static QString Get_INTITULE_DE_LA_LIGNE_BUDGETAIRE_FOR_GROUPE_DE_PAIE_Hr
                        (const QString &groupe_de_paie_hr);


    static QString Get_INTITULE_COMPTE_BANCAIRE_FOR_intitule_de_la_ligne_budgetaire
                        (const QString &intitule_de_la_ligne_budgetaire);


    static QString GET_LOCALISATION_FOR_EMPLOYEE_PAY_GROUP(const QString &an_employee_PAY_GROUP);

    inline static void setLogFileName(QString logFileName)
    {
        _logFileName = logFileName;
    }

    inline static QString getLogFileName()
    {
        return _logFileName;
    }

    inline static bool isEqualCaseSensitive(const QString &str1,
                                            const QString &str2)
    {
        return (0 == str1.compare(str2, Qt::CaseSensitive));
    }

    inline static bool isEqualCaseInsensitive(const QString &str1,
                                              const QString &str2)
    {
        return (0 == str1.compare(str2, Qt::CaseInsensitive));
    }

    inline static QString prepareSqlStr(QString aStr)
    {
        return aStr.replace("'", "''");
    }

    inline static QString getFileNameWithDateANDCurrentTime(const QString &
                                                            fileName)
    {
        return QString("%1%2%3").arg(fileName,
                                     QDate::currentDate().
                                     toString("-yyyyMMdd"),
                                     QTime::currentTime().
                                     toString("_HHmmss"));
    }

    static void YERITH_CREATE_FOLDER(const QString &aFullPathDir);

    static int start_PROCESS_AND_GET_PROCESS_output_AS_QSTRING(const QString &
                                                               program_executable_location_full_path,
                                                               const
                                                               QStringList &
                                                               program_executable_args,
                                                               QString &
                                                               program_output_IN_OUT);

    /**
     * Returns the size of the output file created
     * by execution of the program 'program' !
     */
    inline static int start_PROCESS_AND_READ_PROCESS_output_INTO_FILE(const
                                                                      QString &
                                                                      program_executable_location_full_path,
                                                                      const
                                                                      QString &
                                                                      program_working_directory_full_path,
                                                                      const
                                                                      QString &
                                                                      output_file_name,
                                                                      const
                                                                      QStringList
                                                                      &
                                                                      program_executable_args)
    {
        return
                        YerothERPAlertUtils::start_PROCESS_AND_READ_PROCESS_output_INTO_FILE
                        (program_executable_location_full_path,
                         QString("%1/%2").arg(program_working_directory_full_path,
                                              output_file_name), program_executable_args);
    }

    /**
     * Returns the size of the output file created
     * by execution of the program 'program' !
     */
    static int start_PROCESS_AND_READ_PROCESS_output_INTO_FILE(const QString &
                                                               program_executable_location_full_path,
                                                               const QString &
                                                               output_file_full_path,
                                                               const
                                                               QStringList &
                                                               program_executable_args);

    static bool GZIP_YERITH_FILE(const QString &program_working_directory_full_path,
                                 const QString &file_full_path);


    static QString generateSqlLike__AS_IS(QString sqlTableColumn,
                                          QString searchStr);

    static QString generateSqlLike(QString sqlTableColumn, QString searchStr);

    static inline QString generateSqlLike(const char *sqlTableColumn,
                                          QString searchStr)
    {
        return YerothERPAlertUtils::generateSqlLike(QString(sqlTableColumn), searchStr);
    }


    static inline QString generateSqlIs(QString sqlTableColumn,
                                        QString searchStr)
    {
        return QString("%1 = \'%2\'").arg(sqlTableColumn,
                                          searchStr.replace("'", "''"));
    }

    static inline QString generateSqlIs(const char *sqlTableColumn,
                                        QString searchStr)
    {
        return YerothERPAlertUtils::generateSqlIs(QString(sqlTableColumn), searchStr);
    }


    inline static void qDebugStrings(QString 			&firstString,
                                     const QStringList 	&aStringList)
    {
        qDebug() << QString("++ %1: ").arg(firstString)
        		 << aStringList;
    }


    inline static void qDebugStrings(const char *firstString,
                                     QString 	secondString = "")
    {
        qDebug() << QString("++ %1: %2").arg(firstString,
        									 secondString);
    }

    inline static void qDebugStrings(const char *firstString,
                                     const char *secondString = "")
    {
        qDebug() << QString("++ %1: %2").arg(firstString,
        									 secondString);
    }

    inline static void qDebugStrings(QString  	&firstString,
                                     const char *secondString = "")
    {
        qDebug() << QString("++ %1: %2").arg(firstString,
        									 secondString);
    }

    inline static void qDebugStrings(QString  &firstString,
                                     QString  secondString = "")
    {
        qDebug() << QString("++ %1: %2").arg(firstString,
        									 secondString);
    }


    static bool execQuery(const QString &strQuery,
                          YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger = 0);

    static int execQuery(QSqlQuery &query, const QString &strQuery,
                         YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger = 0);

    static int execQuery(QSqlQuery &query,
                         YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger = 0);

    static QString get_text(const QVariant &qv);

    static int getNextIdFromTable(const QString &tableName);

    inline static QByteArray md5Hash(QString data)
    {
        return QCryptographicHash::hash(data.toLatin1(),
                                        QCryptographicHash::Md5);
    }


    static inline QString GET_REFERENCE_RECU_PAIEMENT_CLIENT(QString fixedNumber)
    {
        return YerothERPAlertUtils::GET_REFERENCE_RECU_SUFFIX(YerothERPAlertUtils::PREFIX_RECU_PAIEMENT_CLIENT,
                                                              fixedNumber);
    }

    static inline QString GET_REFERENCE_RECU_SUFFIX(const QString &prefix,
                                                    const QString & fixedNumber)
    {
        return QString("%1%2")
                .arg(prefix,
                     QString("%1-%2-%3")
                        .arg(QDate::currentDate().toString("yyyyMMdd"),
                             QTime::currentTime().toString("hhmmss"),
                             fixedNumber));
    }


    static const QString PREFIX_RECU_PAIEMENT_CLIENT;


    static const QString USERS;
    static const QString TITRES;
    static const QString LOCALISATIONS;
    static const QString CATEGORIES;
    static const QString CLIENTS;
    static const QString FOURNISSEURS;
    static const QString ALERTES;
    static const QString CONDITIONS_ALERTES;
    static const QString COURRIERS_ALERTES;
    static const QString STOCKS;
    static const QString STOCKS_VENDU;

    static const QString EMPTY_STRING;

    static const QString DATE_FORMAT;

    static const QString TIME_FORMAT;

    static const QString DB_DATE_FORMAT;

    static const QString APROPOS_MSG;

    static const QString APPLICATION_NAME;

    static const QString LOCALHOST;

    static const QString LOCALHOST_IP_ADDRESS;

    static const QString STRING_OUI;

    static const QString STRING_NON;

    static const unsigned int FACTURE_PETIT_NOM_ARTICLE_MAX_CHARS;

    static const unsigned int STRING_MAX_CHARS;

    static const QString INFERIEUR_OU_EGAL;
    static const QString SUPERIEUR;

    static const QChar SLASH_CHAR;


    enum TYPEDENCAISSEMENT
    {
        ENCAISSEMENT_AVANCE_DE_CASH = 10,
        ENCAISSEMENT_COMPTANT = 20,
        ENCAISSEMENT_CHEQUE = 30,
        ENCAISSEMENT_TELEPHONE = 40,
        ENCAISSEMENT_BANCAIRE = 50,
        ENCAISSEMENT_VIREMENT_BANCAIRE = 60,
        ENCAISSEMENT_CHARGE_FINANCIERE_ANNULE = 70,
        ENCAISSEMENT_INDEFINI = 80
    };


    enum TYPEDEDECAISSEMENT
    {
        DECAISSEMENT_COMPTANT = 603,
        DECAISSEMENT_CHEQUE = 604,
        DECAISSEMENT_TELEPHONE = 605,
        DECAISSEMENT_BANCAIRE = 606,
        DECAISSEMENT_VIREMENT_BANCAIRE = 607,
        DECAISSEMENT_RETOUR_ACHAT_DUN_CLIENT = 608,
        DECAISSEMENT_POUR_PROGRAMME_DE_FIDELITE_CLIENT = 609,
        DECAISSEMENT_PAYEMENT_SALAIRE = 610,
        DECAISSEMENT_INDEFINI = 630,
    };


private:

    static QString _mainWorkingDirectory;
    static QString _logFileName;
};



#define YERITH_DELETE_FREE_POINTER_NOW(P) \
{ \
	if (0 != P) \
	{ \
		delete P; \
	} \
}



/**
 * Macros to facilitate the use of YerothERPAlertUtils static methods
 */

#define FILE_NAME_WITH_CURRENT_DATE_AND_TIME(F) YerothERPAlertUtils::getFileNameWithDateANDCurrentTime(F)

#define SET_APPLICATION_STYLE QApplication::setStyle( new QCDEStyle );

#define QDEBUG_STRING_OUTPUT_1(X) YerothERPAlertUtils::qDebugStrings(X, "")

#define QDEBUG_STRING_OUTPUT_2_BOOL(X, Y) YerothERPAlertUtils::qDebugStrings(X, BOOL_TO_STRING(Y))

#define QDEBUG_STRING_OUTPUT_2_N(X, Y) YerothERPAlertUtils::qDebugStrings(X, QString::number(Y))

#define QDEBUG_STRING_OUTPUT_2(X, Y) YerothERPAlertUtils::qDebugStrings(X, Y)

#define QDEBUG_STRING_OUTPUT_QSTRINGLIST(X, Y) YerothERPAlertUtils::qDebugStrings(X, Y)

#define BOOL_TO_STRING(B) (B ? "True" : "False")

//Get the value of an QSqlRecord when given as value R
#define GET_SQL_RECORD_DATA(R,V) YerothERPAlertUtils::get_text(R.value(V))

//Get the MD5 hash of value X
#define MD5_HASH(X) YerothERPAlertUtils::md5Hash(X)

//Precondition: X is of type QString and has latin accents.
#define FROM_UTF8_STRING(X) QString::fromUtf8(X.toStdString().c_str())

#define FROM_UTF8_STRING_FROM_CHAR(X) QString::fromUtf8(QObject::tr(X).toStdString().c_str())

#define GENERATE_SQL_LIKE_STMT(COLUMN, SEARCH_STR) \
	YerothERPAlertUtils::generateSqlLike(COLUMN, SEARCH_STR)

#define GENERATE_SQL_IS_STMT(COLUMN, SEARCH_STR) \
	YerothERPAlertUtils::generateSqlIs(COLUMN, SEARCH_STR)

#define GENERATE_SQL_IS_NOT_EMPTY(COLUMN) \
	YerothERPAlertUtils::generateSqlIsNotEmpty(COLUMN)

#define GENERATE_SQL_IS_EMPTY(COLUMN) \
	YerothERPAlertUtils::generateSqlIsEmpty(COLUMN)


#define GET_CURRENT_DATE QDate::currentDate()

#define GET_CURRENT_STRING_DATE QDate::currentDate().toString(YerothERPAlertUtils::DATE_FORMAT)

#define CURRENT_TIME QTime::currentTime().toString(YerothERPAlertUtils::TIME_FORMAT)

#define FILE_NAME_CURRENT_TIME(F) YerothERPAlertUtils::getFileNameWithCurrentTime(F)

#define DATE_TO_STRING(D) D.toString(YerothERPAlertUtils::DATE_FORMAT)

#define GET_DATE_FROM_STRING(D) QDate::fromString(D, YerothERPAlertUtils::DATE_FORMAT)

#define TIME_TO_STRING(D) D.toString(YerothERPAlertUtils::TIME_FORMAT)

#define DATE_TO_DB_FORMAT_STRING(D) D.toString(YerothERPAlertUtils::DB_DATE_FORMAT)

#define SET_DATE_TO_STRING(D) D.toString(YerothERPAlertUtils::DATE_FORMAT)

#define POPULATE_COMBOBOX(C, T, F)  YerothERPAlertUtils::populateComboBox(*C, T, F)

#define POPULATE_COMBOBOX_MISSING(C, ACONTENT, TABLENAME, FIELD)  YerothERPAlertUtils::populateComboBoxMissing(*C, ACONTENT, TABLENAME, FIELD)

#ifdef YERITH_FRANCAIS_LANGUAGE
#define GET_NUM_STRING(NUM) YerothERPAlertUtils::frenchLocale.toString(NUM)
#define GET_DOUBLE_STRING(NUM) YerothERPAlertUtils::frenchLocale.toString(NUM, 'f', 2)
#define GET_DOUBLE_STRING_P(NUM, P) YerothERPAlertUtils::frenchLocale.toString(NUM, 'f', P)
#define GET_CURRENCY_STRING_NUM(NUM) YerothERPAlertUtils::frenchLocale.toString(NUM, 'f', 2).append(" FCFA")
#define GET_CURRENCY_STRING_NUM_P(NUM, P) YerothERPAlertUtils::frenchLocale.toString(NUM, 'f', P).append(" FCFA")

#define GET_MONTH_NAME_LOCALIZED(M) YerothERPAlertUtils::frenchLocale.monthName(M)
#endif

#ifdef YERITH_ENGLISH_LANGUAGE
#define GET_NUM_STRING(NUM) YerothERPAlertUtils::englishLocale.toString(NUM)
#define GET_DOUBLE_STRING(NUM) YerothERPAlertUtils::englishLocale.toString(NUM, 'f', 2)
#define GET_DOUBLE_STRING_P(NUM, P) YerothERPAlertUtils::englishLocale.toString(NUM, 'f', P)
#define GET_CURRENCY_STRING_NUM(NUM) YerothERPAlertUtils::englishLocale.toString(NUM, 'f', 2).append(" FCFA")
#define GET_CURRENCY_STRING_NUM_P(NUM, P) YerothERPAlertUtils::englishLocale.toString(NUM, 'f', P).append(" FCFA")

#define GET_MONTH_NAME_LOCALIZED(M) YerothERPAlertUtils::englishLocale.monthName(M)
#endif

#endif /* SRC_YERITH_UTILS_HPP_ */
