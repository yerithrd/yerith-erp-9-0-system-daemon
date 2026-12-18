/*
 * yerith-erp-9-0-system-daemon-entity-Pay_Group.cpp
 *
 *  Created on: Dec 28, 2020
 *      Author: yerith-xavier
 */

#include "src/entities/yerith-erp-9-0-system-daemon-entity-Pay_Group.hpp"


#include "src/entities/yerith-erp-9-0-system-daemon-entity-Employe.hpp"


#include "src/yerith-erp-9-0-system-daemon-database.hpp"

#include "src/utils/yerith-erp-database-table-column.hpp"



double _PayGroup::apply_an_Employee_PAYMENT(_Employee *anEmployee)
{
    if (0 == anEmployee)
    {
        return 0.0;
    }


    if (! _PayGroup::check___validity__OF_EMPLOYEE_Group_Appartenance(_designation, anEmployee))
    {
        return 0.0;
    }


    double montly_amount_real = monthly_amount - (monthly_amount * montly_taxes / 100.0);


    if (! anEmployee->groupe_dun_employe__TO__payments.contains(_designation))
    {
        anEmployee->groupe_dun_employe__TO__payments
                        .insert(_designation,
                                montly_amount_real);
    }
    else
    {
        double previous_value = anEmployee->groupe_dun_employe__TO__payments.value(_designation);
        double new_value = previous_value + montly_amount_real;

        anEmployee->groupe_dun_employe__TO__payments
                        .insert(_designation,
                                new_value);
    }


    return montly_amount_real;
}


bool _PayGroup::check___validity__OF_EMPLOYEE_Group_Appartenance(QString employee_group_name,
                                                                 _Employee *an_employee_RECORD)
{
    bool authorized_payment = false;

    if (0 == an_employee_RECORD)
    {
        return authorized_payment;
    }

    QString query = QString("SELECT %1 FROM %2 WHERE %3 = '%4' AND %5 <= '%6' AND '%7' <= %8")
                        .arg(YerothDatabaseTableColumn::GROUPE_DE_PAIE_HR,
                             YerothERPDatabase::PERIODES_DAPPARTENANCE_GROUPES_DE_PAIE_HR,
                             YerothDatabaseTableColumn::NOM_ENTREPRISE,
                             an_employee_RECORD->_nom_entreprise,
                             YerothDatabaseTableColumn::DATE_DE_DEBUT_DAPPARTENANCE,
                             DATE_TO_DB_FORMAT_STRING(GET_CURRENT_DATE),
                             DATE_TO_DB_FORMAT_STRING(GET_CURRENT_DATE),
                             YerothDatabaseTableColumn::DATE_DE_FIN_DAPPARTENANCE);

//    QDEBUG_STRING_OUTPUT_2("check___validity__OF_EMPLOYEE_Group_Appartenance -- query",
//                            query);

    QSqlQuery a_sql_query;

    int querySize = YerothERPAlertUtils::execQuery(a_sql_query,
                                                   query);

//    QDEBUG_STRING_OUTPUT_2_N("check___validity__OF_EMPLOYEE_Group_Appartenance -- querySize",
//                              querySize);

    if (querySize > 0)
    {
        QString cur_groupe_de_paie_hr;

        QSqlRecord record_groupe_de_pair_hr;

        while(a_sql_query.next())
        {
            record_groupe_de_pair_hr = a_sql_query.record();

            cur_groupe_de_paie_hr =
                GET_SQL_RECORD_DATA(record_groupe_de_pair_hr,
                                    YerothDatabaseTableColumn::GROUPE_DE_PAIE_HR);

//            qDebug() << QString("cur_groupe_de_paie_hr %1 VS. %2....")
//                                        .arg(cur_groupe_de_paie_hr,
//                                             _designation);

            if (YerothERPAlertUtils::isEqualCaseInsensitive(employee_group_name, cur_groupe_de_paie_hr))
            {
//                QDEBUG_STRING_OUTPUT_2("OK ....", cur_groupe_de_paie_hr);

                return true;
            }
        }
    }

    return authorized_payment;
}
