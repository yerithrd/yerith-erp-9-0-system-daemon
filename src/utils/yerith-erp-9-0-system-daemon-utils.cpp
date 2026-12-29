/*
 * yerith-erp-9-0-system-daemon-utils.cpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#include "yerith-erp-9-0-system-daemon-utils.hpp"


#include "src/yerith-erp-9-0-system-daemon-runtime-pay.hpp"

#include "src/yerith-erp-9-0-system-daemon-database.hpp"

#include "src/utils/yerith-erp-database-table-column.hpp"


#include "src/yerith-erp-9-0-system-daemon-logger.hpp"

#include <QtCore/QDebug>
#include <QtCore/QDate>
#include <QtCore/QBuffer>
#include <QtCore/QProcess>

#include <QtSql/QSqlRecord>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>

#include <QtWidgets/QLabel>
#include <QtGui/QPainter>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>

QString YerothERPAlertUtils::_mainWorkingDirectory("");

QString YerothERPAlertUtils::_logFileName("yerith-erp-9-0-system-daemon.log");


const QString YerothERPAlertUtils::PREFIX_RECU_PAIEMENT_CLIENT("PAI-");


const QString YerothERPAlertUtils::USERS("users");
const QString YerothERPAlertUtils::TITRES("titres");
const QString YerothERPAlertUtils::LOCALISATIONS("localisations");
const QString YerothERPAlertUtils::CATEGORIES("categories");
const QString YerothERPAlertUtils::CLIENTS("clients");
const QString YerothERPAlertUtils::FOURNISSEURS("fournisseurs");
const QString YerothERPAlertUtils::ALERTES("alertes");
const QString YerothERPAlertUtils::CONDITIONS_ALERTES("conditions_alertes");
const QString YerothERPAlertUtils::COURRIERS_ALERTES("courriers_alertes");
const QString YerothERPAlertUtils::STOCKS("stocks");
const QString YerothERPAlertUtils::STOCKS_VENDU("stocks_vendu");

const QString YerothERPAlertUtils::EMPTY_STRING("");

const QString YerothERPAlertUtils::DATE_FORMAT("dd.MM.yyyy");

const QString YerothERPAlertUtils::TIME_FORMAT("HH:mm:ss");

const QString YerothERPAlertUtils::DB_DATE_FORMAT("yyyy-MM-dd");

const QString YerothERPAlertUtils::LOCALHOST("localhost");

const QString YerothERPAlertUtils::LOCALHOST_IP_ADDRESS("127.0.0.1");

const QString YerothERPAlertUtils::STRING_OUI("oui");

const QString YerothERPAlertUtils::STRING_NON("non");

const unsigned int YerothERPAlertUtils::FACTURE_PETIT_NOM_ARTICLE_MAX_CHARS(12);

const unsigned int YerothERPAlertUtils::STRING_MAX_CHARS(18);

const QString YerothERPAlertUtils::INFERIEUR_OU_EGAL("<=");

const QString YerothERPAlertUtils::SUPERIEUR(">");

const QChar YerothERPAlertUtils::SLASH_CHAR('/');




bool YerothERPAlertUtils::UPDATE_LIGNE_BUDGETAIRE(double    amount_to_update_Remove_OR_Add,
                                                  bool      toRemove,
                                                  QString   intitule_de_la_ligne_budgetaire)
{
    bool success = false;

    if (0 != YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object)
    {
        YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object->start_db_transaction();
    }
    else
    {
        return success;
    }


    QSqlRecord ligne_budgetaire_RECORD;

    YerithSqlTableModel &lignes_budgetaires_TableModel =
        YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getSqlTableModel_lignes_budgetaires();

    lignes_budgetaires_TableModel
            .yerithSetFilter_WITH_where_clause(
                QString("%1 = '%2'")
                .arg(YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
                     intitule_de_la_ligne_budgetaire));

    int lignesBudgetairesRowCount =
            lignes_budgetaires_TableModel.easySelect("src/utils/yerith-erp-9-0-system-daemon-utils.cpp", 110);

    if (lignesBudgetairesRowCount > 0)
    {
        ligne_budgetaire_RECORD = lignes_budgetaires_TableModel.record(0);

        QString montant_RESTANT_de_la_ligne_budgetaire =
                GET_SQL_RECORD_DATA(ligne_budgetaire_RECORD,
                                    YerothDatabaseTableColumn::montant_RESTANT_de_la_ligne_budgetaire);

//        QDEBUG_STRING_OUTPUT_2_N("amount_to_update_Remove_OR_Add",
//                                  amount_to_update_Remove_OR_Add);

        int amount_result_to_update_Remove_OR_Add;

        if (toRemove)
        {
//           QDEBUG_STRING_OUTPUT_1("toRemove");
           amount_result_to_update_Remove_OR_Add = -1 * qFabs(amount_to_update_Remove_OR_Add);
        }
        else
        {
//            QDEBUG_STRING_OUTPUT_1("toAdd");
            amount_result_to_update_Remove_OR_Add = qFabs(amount_to_update_Remove_OR_Add);
        }

        double NOUVEAU_montant_RESTANT_de_la_ligne_budgetaire =
                montant_RESTANT_de_la_ligne_budgetaire.toDouble() + amount_result_to_update_Remove_OR_Add;

//        QDEBUG_STRING_OUTPUT_2_N("NOUVEAU_montant_RESTANT_de_la_ligne_budgetaire",
//                                  NOUVEAU_montant_RESTANT_de_la_ligne_budgetaire);


        QString put_BACK_MONEY_on_BUDGET_LINE =
                QString("UPDATE %1 SET %2='%3' where %4='%5'")
                    .arg(YerothERPDatabase::LIGNES_BUDGETAIRES,
                         YerothDatabaseTableColumn::montant_RESTANT_de_la_ligne_budgetaire,
                         QString::number(NOUVEAU_montant_RESTANT_de_la_ligne_budgetaire),
                         YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
                         intitule_de_la_ligne_budgetaire);

        lignes_budgetaires_TableModel.resetFilter();

        success = YerothERPAlertUtils::execQuery(put_BACK_MONEY_on_BUDGET_LINE);
    }
    else
    {
        lignes_budgetaires_TableModel.resetFilter();

            QString msgBudgetLineNOT_FOUND =
                    QObject::tr ("La LIGNE BUDGÉTAIRE '%1' est "
                                 "inexistante dans la base de donnée!")
                    .arg(intitule_de_la_ligne_budgetaire);


        QDEBUG_STRING_OUTPUT_2("YerothERPAlertUtils::UPDATE_LIGNE_BUDGETAIRE", msgBudgetLineNOT_FOUND);
    }


    if (0 != YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object)
    {
        YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object->commit_db_transaction();
    }

    return success;
}


QString YerothERPAlertUtils::
            Get_INTITULE_DE_LA_LIGNE_BUDGETAIRE_FOR_GROUPE_DE_PAIE_Hr
                (const QString &groupe_de_paie_hr)
{
    QString result_INTITULE_DE_LA_LIGNE_BUDGETAIRE;

    QString strQuery = QString("select %1 from %2 where %3='%4'")
                        .arg(YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
                             YerothERPDatabase::GROUPES_DE_PAIE_hr,
                             YerothDatabaseTableColumn::DESIGNATION,
                             groupe_de_paie_hr);

    QSqlQuery query;

    int querySize = YerothERPAlertUtils::execQuery(query, strQuery);

    if (1 == querySize)
    {
        if (query.next())
        {
            QSqlRecord groupe_de_paie_hr_Record = query.record();

            result_INTITULE_DE_LA_LIGNE_BUDGETAIRE =
                GET_SQL_RECORD_DATA(groupe_de_paie_hr_Record,
                                    YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire);
        }
    }

    return result_INTITULE_DE_LA_LIGNE_BUDGETAIRE;
}


QString YerothERPAlertUtils::Get_INTITULE_COMPTE_BANCAIRE_FOR_intitule_de_la_ligne_budgetaire(const QString &intitule_de_la_ligne_budgetaire)
{
//    QString result_INTITULE_DU_COMPTE_BANCAIRE;
//
//
//    YerithSqlTableModel &LIGNES_BUDGETAIRES =
//        _allWindows->getSqlTableModel_lignes_budgetaires();
//
//
//    QString QUERY_intitule_du_compte_bancaire_LIGNE_BUDGETAIRE =
//                YerothERPAlertUtils::generateSqlIs(YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
//                                           intitule_de_la_ligne_budgetaire);
//
//
//    LIGNES_BUDGETAIRES
//        .yerithSetFilter_WITH_where_clause
//            (QUERY_intitule_du_compte_bancaire_LIGNE_BUDGETAIRE);
//
//
//    int rowCount =
//            LIGNES_BUDGETAIRES.easySelect("src/utils/yerith-erp-utils.cpp", 3482);
//
//
//    if (1 == rowCount)
//    {
//        QSqlRecord a_qsql_record = LIGNES_BUDGETAIRES.record(0);
//
//        result_INTITULE_DU_COMPTE_BANCAIRE =
//            GET_SQL_RECORD_DATA(a_qsql_record,
//                                YerothDatabaseTableColumn::INTITULE_DU_COMPTE_BANCAIRE);
//
//    }
//
//
//    return result_INTITULE_DU_COMPTE_BANCAIRE;
}


QString YerothERPAlertUtils::GET_LOCALISATION_FOR_EMPLOYEE_PAY_GROUP(const QString &an_employee_PAY_GROUP)
{
//	QString CUR_GET_employee_pay_group_LOCALISATION_ONLY =
//        QString("select %1 from %2 where %3='%4'")
//            .arg(YerothDatabaseTableColumn::LOCALISATION,
//                 YerothERPDatabase::GROUPES_DE_PAIE_hr,
//                 YerothDatabaseTableColumn::DESIGNATION,
//                 an_employee_PAY_GROUP);
//
//	QSqlQuery a_qsql_query;
//
//	int query_size =
//        YerothERPAlertUtils::execQuery(a_qsql_query,
//                               CUR_GET_employee_pay_group_LOCALISATION_ONLY);
//
//	if (query_size > 0   &&
//        a_qsql_query.next())
//	{
//		return a_qsql_query.value(0).toString();
//	}
//
//	return YerothERPAlertUtils::EMPTY_STRING;
}


void YerothERPAlertUtils::YERITH_CREATE_FOLDER(const QString &aFullPathDir)
{
    QFileInfo aFullPathDirInfo(aFullPathDir);

    if (!aFullPathDirInfo.exists())
    {
        qDebug() << "[YerothERPAlertUtils] YERITH_CREATE_FOLDER"
                 << QString("Folder '%1' does not exist !").arg(aFullPathDir);

        QDir tempFileDir;

        if (tempFileDir.mkpath(aFullPathDir))
        {
            qDebug() << "[YerothERPAlertUtils] YERITH_CREATE_FOLDER"
                     << QString("Created folder '%1' !").arg(aFullPathDir);
        }
        else
        {
            qDebug() << "[YerothERPAlertUtils] YERITH_CREATE_FOLDER"
                     << QString("Could not Create folder '%1' !").arg(aFullPathDir);
        }
    }
}


int YerothERPAlertUtils::start_PROCESS_AND_GET_PROCESS_output_AS_QSTRING(const
                                                                         QString
                                                                         &
                                                                         program_executable_location_full_path,
                                                                         const
                                                                         QStringList
                                                                         &
                                                                         program_executable_args,
                                                                         QString
                                                                         &
                                                                         program_output_IN_OUT)
{
    program_output_IN_OUT.clear();

    QProcess A_YERITH_PROCESS;

    A_YERITH_PROCESS.start(program_executable_location_full_path,
                           program_executable_args);

//    qDebug() << "program_executable_location_full_path: " << program_executable_location_full_path;
//    qDebug() << "program_executable_args: " << program_executable_args;

    if (!A_YERITH_PROCESS.waitForFinished())
    {
        return -1;
    }

    program_output_IN_OUT.append(A_YERITH_PROCESS.readAllStandardOutput().
                                 trimmed());

    return program_output_IN_OUT.size();
}


int YerothERPAlertUtils::start_PROCESS_AND_READ_PROCESS_output_INTO_FILE(const
                                                                         QString
                                                                         &
                                                                         program_executable_location_full_path,
                                                                         const
                                                                         QString
                                                                         &
                                                                         output_file_full_path,
                                                                         const
                                                                         QStringList
                                                                         &
                                                                         program_executable_args)
{
    QProcess A_YERITH_PROCESS;

    A_YERITH_PROCESS.start(program_executable_location_full_path,
                           program_executable_args);

    if (!A_YERITH_PROCESS.waitForFinished())
    {
        return -1;
    }

    QFile tmpFile(output_file_full_path);

    if (tmpFile.open(QFile::WriteOnly))
    {
        tmpFile.write(A_YERITH_PROCESS.readAllStandardOutput().trimmed());
    }
    else
    {
        return -1;
    }

    int output_file_size = tmpFile.size();

    tmpFile.close();

    return output_file_size;
}


bool
YerothERPAlertUtils::
GZIP_YERITH_FILE(const QString &program_working_directory_full_path,
                 const QString &file_full_path)
{
    QStringList gzipPROG_ARGS;

    gzipPROG_ARGS.append(file_full_path);

    int file_size =
                    YerothERPAlertUtils::start_PROCESS_AND_READ_PROCESS_output_INTO_FILE
                    ("/usr/bin/gzip",
                     program_working_directory_full_path,
                     QString("%1.gz").arg(file_full_path),
                     gzipPROG_ARGS);
    return (file_size >= 0);
}


QString YerothERPAlertUtils::generateSqlLike__AS_IS(QString sqlTableColumn,
		QString searchStr)
{
	QString result;

	searchStr.replace("'", "''");

	result.append(sqlTableColumn)
          .append(QString(" LIKE '%1'")
                    .arg(searchStr));

	return result;
}

QString YerothERPAlertUtils::generateSqlLike(QString sqlTableColumn, QString searchStr)
{
	QString result;

	searchStr.replace("'", "''");

	result.append(sqlTableColumn)
          .append(" LIKE '%")
          .append(searchStr)
          .append("%' ");

	return result;
}


bool YerothERPAlertUtils::execQuery(const QString &strQuery,
                                    YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger)
{
    //qDebug() << "[YerothERPAlertUtils][execQuery]";

    QSqlQuery query;
    query.prepare(strQuery);
    bool success = query.exec();

    //qDebug() << "\t[" << success << "]" << query.executedQuery();

    if (logger)
    {
        logger->log("execQuery",
                    QString("[%1] %2").arg(BOOL_TO_STRING(success),
                                           query.executedQuery()));
    }

    if (!success)
    {
        if (logger)
        {
            *logger << "\t\t[reason for failing] " << query.lastError().
                    text() << "\n";
        }
        else
        {
            qDebug() << "\t\t[reason for failing] " << query.lastError();
        }
    }

    return success;
}


int YerothERPAlertUtils::execQuery(QSqlQuery &query, const QString &strQuery,
                                   YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger)
{
    //qDebug() << "[YerothERPAlertUtils][execQuery]";

    query.prepare(strQuery);
    bool success = query.exec();

    //qDebug() << "\t[" << success << "]" << query.executedQuery();

    if (logger)
    {
        logger->log("execQuery",
                    QString("[%1] %2").arg(BOOL_TO_STRING(success),
                                           query.executedQuery()));
    }

    if (!success)
    {
        if (logger)
        {
            *logger << "\t\t[reason for failing] " << query.lastError().
                    text() << "\n";
        }
        else
        {
            qDebug() << "\t\t[reason for failing] " << query.lastError();
        }
        return -1;
    }

    return query.size();
}

int YerothERPAlertUtils::execQuery(QSqlQuery &query,
                                   YERITH_ERP_SYSTEM_DAEMON_LOGGER *logger)
{
    //qDebug() << "[YerothERPAlertUtils][execQuery]";

    bool success = query.exec();

    //qDebug() << "\t[" << success << "]" << query.executedQuery();

    if (logger)
    {
        logger->log("execQuery",
                    QString("[%1] %2").arg(BOOL_TO_STRING(success),
                                           query.executedQuery()));
    }

    if (!success)
    {
        if (logger)
        {
            *logger << "\t\t[reason for failing] " << query.lastError().
                    text() << "\n";
        }
        else
        {
            qDebug() << "\t\t[reason for failing] " << query.lastError();
        }
        return -1;
    }

    return query.size();
}


int YerothERPAlertUtils::getNextIdFromTable(const QString &tableName)
{
    //qDebug() << "[YerenUtils::getLastIdFromTable()] : next id from table '" << tableName << "'";
    QString strQuery("SELECT id FROM ");
    strQuery.append(tableName);

    QSqlQuery query(strQuery);
    QSqlRecord rec = query.record();

    if (query.last())
    {
        int lastId = query.value(0).toInt();
        ++lastId;
        //qDebug() << "\t next id 1: " << lastId;
        return lastId;
    }

    return 0;
}

QString YerothERPAlertUtils::get_text(const QVariant &qv)
{
    QString retStr;

    switch (qv.type())
    {
    case QVariant::UInt:
        return QString::number(qv.toUInt());

    case QVariant::Int:
        return QString::number(qv.toInt());

    case QVariant::Double:
        return QString::number(qv.toDouble(), 'f', 2);

    case QVariant::ULongLong:
        return QString::number(qv.toULongLong());

    case QVariant::LongLong:
        return QString::number(qv.toLongLong());

    case QVariant::Char:
        retStr = QString(qv.toChar());
        break;

    case QVariant::String:
        retStr = QString(qv.toString());
        break;

    case QVariant::Bool:
        retStr.append(qv.toBool());
        break;

    case QVariant::Date:
        retStr = DATE_TO_STRING(qv.toDate());
        break;

    case QVariant::Time:
        retStr = TIME_TO_STRING(qv.toTime());
        break;

    default:
        retStr = QString(qv.type());
        break;
    }

    return YerothERPAlertUtils::prepareSqlStr(retStr);
}
