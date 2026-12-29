/*
 * yerith-erp-9-0-system-daemon-runtime-pay.hpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#include "yerith-erp-9-0-system-daemon-runtime-pay.hpp"

#include "src/utils/yerith-erp-sqltable-model.hpp"

#include "src/utils/yerith-erp-payment-processing-information.hpp"

#include "src/entities/yerith-erp-9-0-system-daemon-entity-Pay_Group.hpp"

#include "src/entities/yerith-erp-9-0-system-daemon-entity-Employe.hpp"

#include "src/yerith-erp-9-0-system-daemon-config.hpp"

#include "src/utils/yerith-erp-database-table-column.hpp"


YerothERPDatabase *YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object = 0;


YerithSqlTableModel *YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_tableModel_ligne_budgetaire = 0;

YerithSqlTableModel *YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_tableModel_historique_paiements = 0;

YerithSqlTableModel *YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_tableModel_fournisseurs = 0;



YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP(YerothERPDatabase *database_object)
:YERITH_ERP_SYSTEM_DAEMON_ABSTRACT_ENTITY()
{
    YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::_database_object = database_object;

    _alertesTimer = new QTimer(this);


    //ALERT_QUANTITY_TIME_INTERVAL
    QString strQuery("SELECT valeur_configuration FROM configurations");

    strQuery.append(" WHERE nom_configuration = 'HUMAN_RESOURCE_PAY_YERITH_ERP_3_TIME_INTERVAL'");

    QSqlQuery query;

    QSqlRecord aConfigurationRecord;

    int querySize = YerothERPAlertUtils::execQuery(query, strQuery);


	_dbusServer->YRI_slot_refresh_SELECT_DB_MYSQL__CALLED
					(QString("%1;%2;%3")
						.arg("configurations.PAY_SUPPLIER_HUMAN_RESOURCE_YERITH_ERP_3_TIME_INTERVAL",
							 "yerith-erp-9-0-system-daemon-runtime-pay.cpp",
							 QString::number(32)));

    bool success = (querySize > 0);

    if (success)
    {
        if (query.next())
        {
            aConfigurationRecord = query.record();

            _alertesTimeIntervall = 1000 * GET_SQL_RECORD_DATA(aConfigurationRecord,
                                                               "valeur_configuration").toInt();
            //qDebug() << "_alertesTimeIntervall: " << _alertesTimeIntervall;
        }
    }
    else
    {
        qDebug() << "\t\t[reason for failing] couldn't read "
                 "yerith_erp_3 time interval for performing "
                 "database yerith_erp_3 query for HR payments: "
                 << query.lastError();
    }


    {
        QString strQuery_YERITH_ERP_3_0_FOLDER_FOR_SUPPLIER_PAYMENT
						("SELECT valeur_configuration FROM configurations");

        strQuery_YERITH_ERP_3_0_FOLDER_FOR_SUPPLIER_PAYMENT
			.append(" WHERE nom_configuration = 'DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT_YERITH_ERP_3'");

        query.clear();

        querySize =
        		YerothERPAlertUtils::execQuery(query,
                                               strQuery_YERITH_ERP_3_0_FOLDER_FOR_SUPPLIER_PAYMENT);


    	_dbusServer->YRI_slot_refresh_SELECT_DB_MYSQL__CALLED
    					(QString("%1;%2;%3")
    						.arg("configurations.DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT_YERITH_ERP_3",
    							 "yerith-erp-9-0-system-daemon-RUNTIME-pay.cpp",
    							 QString::number(75)));


        success = (querySize > 0);

        if (success)
        {
            if (query.next())
            {
                aConfigurationRecord.clear();

                aConfigurationRecord = query.record();

                _DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT =
                                GET_SQL_RECORD_DATA(aConfigurationRecord,
                                                    "valeur_configuration");

//                QDEBUG_STRING_OUTPUT_2("_DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT *",
//                                        _DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT);
            }
        }
        else
        {
            qDebug() << "\t\t[reason for failing] couldn't read "
                        "yerith_erp_3 HR payment folder " << query.lastError();
        }
    }


    _tableModel_ligne_budgetaire = new YerithSqlTableModel(YerothERPDatabase::LIGNES_BUDGETAIRES);

    _tableModel_historique_paiements = new YerithSqlTableModel(YerothERPDatabase::PAIEMENTS);

    _tableModel_fournisseurs = new YerithSqlTableModel(YerothERPDatabase::FOURNISSEURS);



    connect(_alertesTimer, SIGNAL(timeout()), this, SLOT(do_payments_to_employee()));


    //do_payments_to_employee() is called every _alertesTimeIntervall ms
    _alertesTimer->start(_alertesTimeIntervall);
}


YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::~YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP()
{
    delete _tableModel_fournisseurs;
    delete _tableModel_historique_paiements;
}


int YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getNextIdFromTable(const QString &tableName)
{
    //qDebug() << "[YerithUtils::getLastIdFromTable()] : next id from table '" << tableName << "'";
    QString
    strQuery(QString("SELECT %1 FROM %2 ORDER BY %3 DESC LIMIT 0, 1").arg
             (YerothDatabaseTableColumn::ID, tableName,
              YerothDatabaseTableColumn::ID));

    QSqlQuery query(strQuery);
    QSqlRecord rec = query.record();

    if (query.last())
    {
        int lastId = query.value(0).toInt();
        ++lastId;
//        qDebug() << "\t next id 1: " << lastId;
        return lastId;
    }

    return 0;
}


YerithSqlTableModel &YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getSqlTableModel_lignes_budgetaires()
{
	_tableModel_ligne_budgetaire->resetFilter("src/yerith-erp-9-0-system-daemon-runtime-pay.cpp", 172);
    return *_tableModel_ligne_budgetaire;
}


YerithSqlTableModel &YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getSqlTableModel_paiements()
{
    _tableModel_historique_paiements->resetFilter("src/yerith-erp-9-0-system-daemon-runtime-pay.cpp", 179);
    return *_tableModel_historique_paiements;
}


YerithSqlTableModel &YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getSqlTableModel_fournisseurs()
{
    _tableModel_fournisseurs->resetFilter("src/yerith-erp-9-0-system-daemon-runtime-pay.cpp", 186);
    return *_tableModel_fournisseurs;
}


_PayGroup * YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::create_a_pay_group(QString a_pay_group_name)
{
    QSqlRecord a_pay_group_qsql_record;

    QSqlQuery a_pay_group_sql_query;

    int querySize = 0;

    _PayGroup *new_pay_group = 0;

    QString pay_group_sql_stmt = QString("SELECT * FROM %1 WHERE %2 = '%3';")
                                    .arg(YerothERPDatabase::GROUPES_DE_PAIE_hr,
                                         YerothDatabaseTableColumn::DESIGNATION,
                                         a_pay_group_name);

    a_pay_group_sql_query.clear();

    querySize = YerothERPAlertUtils::execQuery(a_pay_group_sql_query,
                                               pay_group_sql_stmt);

    if (querySize > 0)
    {
        if (a_pay_group_sql_query.next())
        {
            a_pay_group_qsql_record.clear();

            a_pay_group_qsql_record = a_pay_group_sql_query.record();

            new_pay_group = new _PayGroup;


            new_pay_group->_designation = a_pay_group_name;

            new_pay_group->authorized_site =
                    GET_SQL_RECORD_DATA(a_pay_group_qsql_record,
                                        YerothDatabaseTableColumn::LOCALISATION);

            new_pay_group->montly_taxes =
                    GET_SQL_RECORD_DATA(a_pay_group_qsql_record,
                                        YerothDatabaseTableColumn::POURCENTAGE_TAXES_IMPOSABLES).toDouble();

            new_pay_group->monthly_amount =
                    GET_SQL_RECORD_DATA(a_pay_group_qsql_record,
                                        YerothDatabaseTableColumn::MONTANT_A_PAYER_MENSUEL).toDouble();

//            QDEBUG_STRING_OUTPUT_2_N("new_pay_group->montly_taxes",
//                                      new_pay_group->montly_taxes);
//
//            QDEBUG_STRING_OUTPUT_2_N("new_pay_group->monthly_amount",
//                                      new_pay_group->monthly_amount);
        }
    }

    return new_pay_group;
}


bool YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::calculer___salaire__DES___Employes()
{
    bool retValue = false;


    _Employee *an_Employee = 0;

    QSetIterator<_Employee *> an_Employee_iterator(set_of_employee);

//    QDEBUG_STRING_OUTPUT_2_N("calculer___salaire__DES___Employes; NUMBER OF EMPLOYEES",
//                              set_of_employee.size());


    _PayGroup *a_pay_group = 0;

    QString a_salary_group;

    QString a_group_of_employee;


    double payment_amount = 0.0;


    int k_Max = 0;


    while (an_Employee_iterator.hasNext())
    {
        an_Employee = an_Employee_iterator.next();

        if (0 != an_Employee)
        {
            k_Max = an_Employee->_groupe_dun_employe__LIST.size();

            for (int k = 0; k < k_Max; ++k)
            {
                a_group_of_employee = an_Employee->_groupe_dun_employe__LIST.at(k);

                a_salary_group = _groupe_demploye__TO__groupe_de_paye.value(a_group_of_employee);

                if (! paygroupname__TO__paygroupInstance.contains(a_salary_group))
                {
                    a_pay_group = create_a_pay_group(a_salary_group);

                    paygroupname__TO__paygroupInstance.insert(a_salary_group, a_pay_group);
                }
                else
                {
                    a_pay_group = paygroupname__TO__paygroupInstance.value(a_salary_group);
                }

                if (0 != a_pay_group)
                {
                    //Now calculate salary of an employee with taxes included
                    payment_amount = a_pay_group->apply_an_Employee_PAYMENT(an_Employee);

                    retValue = true;
                }
            }
        }
    }

    return retValue;
}


 void YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::naviguer___SUR__TOUS___DES___groupes_demployes()
{
    QList<QString> Current_groupe__dun_employe__LIST;


    QString groupe_de_paie_hr;

    QSqlRecord a_qsql_record;

    QSqlQuery a_sql_query;

    int querySize = 0;


    QString a_group_of_employee;

    _Employee *an_employee = 0;

    QSetIterator<_Employee *> an_employee_iterator(set_of_employee);

    while (an_employee_iterator.hasNext())
    {
       an_employee = an_employee_iterator.next();

        if (0 == an_employee)
        {
            continue;
        }

//        QDEBUG_STRING_OUTPUT_2("an_employee", an_employee->_nom_entreprise);

        Current_groupe__dun_employe__LIST = an_employee->_groupe_dun_employe__LIST;

        for (uint k = 0; k < Current_groupe__dun_employe__LIST.size(); ++k)
        {
            a_sql_query.clear();

            QString queryStr = QString("SELECT %1 FROM %2 WHERE %3 = '%4'")
                                .arg(YerothDatabaseTableColumn::GROUPE_DE_PAIE_HR,
                                     YerothERPDatabase::GROUPES_DEMPLOYES_hr,
                                     YerothDatabaseTableColumn::DESIGNATION,
                                     Current_groupe__dun_employe__LIST.at(k).trimmed());


            querySize = YerothERPAlertUtils::execQuery(a_sql_query,
                                                       queryStr);

            if (querySize > 0)
            {
                while (a_sql_query.next())
                {
                    a_qsql_record.clear();

                    a_qsql_record = a_sql_query.record();

                    groupe_de_paie_hr =
                    GET_SQL_RECORD_DATA(a_qsql_record,
                                        YerothDatabaseTableColumn::GROUPE_DE_PAIE_HR);

                    if (! groupe_de_paie_hr.isEmpty())
                    {
                        _groupe_demploye__TO__groupe_de_paye
                            .insert(Current_groupe__dun_employe__LIST.at(k).trimmed(),
                                    groupe_de_paie_hr);
//
                        a_group_of_employee = Current_groupe__dun_employe__LIST.at(k).trimmed();

//                        QDEBUG_STRING_OUTPUT_2("a group of pay", groupe_de_paie_hr);
                        groupe_de_payes.insert(groupe_de_paie_hr);
                    }
                }
            }
        }
    }

 }


void YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::naviguer___SUR__TOUS___DES___employes()
{
    QString query = QString("SELECT %1, %2 FROM %3 WHERE %4 = '1'")
                        .arg(YerothDatabaseTableColumn::NOM_ENTREPRISE,
                             YerothDatabaseTableColumn::GROUPES_DUN_EMPLOYE,
                             YerothERPDatabase::FOURNISSEURS,
                             YerothDatabaseTableColumn::EMPLOYE);

    _Employee *an_employee_RECORD = 0;

    QSqlRecord a_qsql_record;

    QSqlQuery a_sql_query;


//    QDEBUG_STRING_OUTPUT_2("naviguer___SUR__TOUS___DES___employes; query", query);


    int querySize = YerothERPAlertUtils::execQuery(a_sql_query,
                                                   query);

//    QDEBUG_STRING_OUTPUT_2_N("naviguer___SUR__TOUS___DES___employes; querySize", querySize);

    if (querySize > 0)
    {
        while (a_sql_query.next())
        {
            a_qsql_record.clear();

            a_qsql_record = a_sql_query.record();

            an_employee_RECORD = new _Employee;

            an_employee_RECORD->_nom_entreprise =
                            GET_SQL_RECORD_DATA(a_qsql_record,
                                                YerothDatabaseTableColumn::NOM_ENTREPRISE);

            QString Employe_Group =
                            GET_SQL_RECORD_DATA(a_qsql_record,
                                                YerothDatabaseTableColumn::GROUPES_DUN_EMPLOYE);

            an_employee_RECORD->set__Employee_GROUP(Employe_Group);


            _nom_entreprise__TO__groupe_demploye
                .insert(an_employee_RECORD->_nom_entreprise,
                        Employe_Group);

            QString current_employee_group_name;

            for (uint i = 0; i < an_employee_RECORD->_groupe_dun_employe__LIST.size(); ++i)
            {
                current_employee_group_name = an_employee_RECORD->_groupe_dun_employe__LIST.at(i);

                if (_PayGroup::check___validity__OF_EMPLOYEE_Group_Appartenance(current_employee_group_name,
                                                                                an_employee_RECORD))
                {
//                    an_employee_RECORD->print();

                    bool already_contains = _Employee::yri_set_contains(set_of_employee, an_employee_RECORD);

//                QDEBUG_STRING_OUTPUT_2_BOOL("already_contains", already_contains);

                    if (! already_contains)
                    {
                        set_of_employee.insert(an_employee_RECORD);
                    }
                }
            }

        }
    }
}


void YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::do_payments_to_employee()
{
//      QDEBUG_STRING_OUTPUT_2("YERITH_ERP_SYSTEM_DAEMON_DB_BACKUP_EXPORT_GZ ****",
//                      _YERITH_ERP_3_0_SQL_BACKUP_DIRECTORY);

    naviguer___SUR__TOUS___DES___employes();

    naviguer___SUR__TOUS___DES___groupes_demployes();

    calculer___salaire__DES___Employes();


    QSqlQuery a_qsql_query;


    double anEmployeeSalary = 0.0;


    _Employee *an_Employee = 0;

    QSetIterator<_Employee *> an_Employee_iterator(set_of_employee);


    QString annee_courante = QString::number(GET_CURRENT_DATE.year());

    QString mois_courant = QString::number(GET_CURRENT_DATE.month());


//    QDEBUG_STRING_OUTPUT_2("annee_courante", annee_courante);
//
//    QDEBUG_STRING_OUTPUT_2("mois_courant", mois_courant);


    while (an_Employee_iterator.hasNext())
    {
        anEmployeeSalary = 0.0;

        an_Employee = an_Employee_iterator.next();

//        QDEBUG_STRING_OUTPUT_2("do_payments_to_employee; EMPLOYEE", an_Employee->_nom_entreprise);

        if (0 != an_Employee)
        {
            bool an_Employee_ALREADY_PAID = false;

            a_qsql_query.clear();


            QString query = QString("SELECT id from %1 where %2='%3' AND %4='%5' AND %6='%7'")
            .arg(YerothERPDatabase::SALAIRES,
                 YerothDatabaseTableColumn::ANNEE,
                 annee_courante,
                 YerothDatabaseTableColumn::MOIS,
                 mois_courant,
                 YerothDatabaseTableColumn::NOM_ENTREPRISE,
                 an_Employee->_nom_entreprise);

            int querySize = YerothERPAlertUtils::execQuery(a_qsql_query,
                                                           query);

//            QDEBUG_STRING_OUTPUT_2_N("do_payments_to_employee; SELECT SALAIRES -- querySize",
//                                      querySize);

            if (querySize > 0)
            {
                an_Employee_ALREADY_PAID = true;
            }
            else
            {
                if (! an_Employee_ALREADY_PAID)
                {
                    anEmployeeSalary += an_Employee->get_salary_for_today();

//                    QDEBUG_STRING_OUTPUT_2_N("do_payments_to_employee; SALARY",
//                                             anEmployeeSalary);

                    a_qsql_query.clear();

                    if (anEmployeeSalary > 0)
                    {
                        QString query = QString("INSERT into %1 (%2, %3, %4, %5) values ('%6', '%7', '%8', '%9')")
                        .arg(YerothERPDatabase::SALAIRES,
                             YerothDatabaseTableColumn::ANNEE,
                             YerothDatabaseTableColumn::MOIS,
                             YerothDatabaseTableColumn::MONTANT_PAYE,
                             YerothDatabaseTableColumn::NOM_ENTREPRISE,
                             annee_courante,
                             mois_courant,
                             QString::number(anEmployeeSalary),
                             an_Employee->_nom_entreprise);


                        int querySize = YerothERPAlertUtils::execQuery(a_qsql_query,
                                query);

                        QDEBUG_STRING_OUTPUT_2_N("do_payments_to_employee, querySize", querySize);

//                        if (querySize >= 0)
//                        {
                            QString groupes_de_lemployeNOTES;
                            for (uint k = 0; k < an_Employee->_groupe_dun_employe__LIST.size(); ++k)
                            {
                                groupes_de_lemployeNOTES =
                                groupes_de_lemployeNOTES.append(QString("\"%1\"; ")
                                                                .arg(an_Employee->_groupe_dun_employe__LIST.at(k)));
                            }

                            YerithERPPaymentProcessingInformation a_payment_processing_info(_database_object);
                            a_payment_processing_info._montant_paye = anEmployeeSalary;
                            a_payment_processing_info._nom_entreprise = an_Employee->_nom_entreprise;
                            a_payment_processing_info._NOTES =
                                QObject::tr("PAYEMENT DU SALAIRE pour l'employé(e) '%1' \n\n"
                                            "Groupes salariaux: %2.")
                                .arg(an_Employee->_nom_entreprise,
                                     groupes_de_lemployeNOTES);

                            a_payment_processing_info._reference =
                                QString("%1-SALAIRE-%2")
                                .arg(DATE_TO_STRING(GET_CURRENT_DATE),
                                     a_payment_processing_info._nom_entreprise);

                            a_payment_processing_info._reference.truncate(50);

                            a_payment_processing_info._designation = a_payment_processing_info._reference;
                            a_payment_processing_info._type_de_paiement = YerothERPAlertUtils::DECAISSEMENT_PAYEMENT_SALAIRE;

                            a_payment_processing_info.save_Human_RESOURCE_payment_info_record();
//                            a_payment_processing_info._paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE =
//                                YerothERPAlertUtils::Get_INTITULE_DE_LA_LIGNE_BUDGETAIRE_FOR_GROUPE_DE_PAIE_Hr();
//                        }

                    }
                }
            }
        }
    }

//    if (_DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT.isEmpty())
//    {
//        _DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT =
//                        QString("%1/%2").
//                        arg(YerenConfig::YERITH_ERP_3_0_PROPERTIES_CONFIGURATION_FOLDER,
//                            "YERITH_pdf_payment_folder");
//    }

//    YerothERPAlertUtils::YERITH_CREATE_FOLDER(_DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT);


//      QDEBUG_STRING_OUTPUT_2("_DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT ***",
//                      _DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT );


}






