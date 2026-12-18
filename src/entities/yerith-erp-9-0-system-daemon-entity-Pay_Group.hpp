/*
 * yerith-erp-9-0-system-daemon-entity-Pay_Group.hpp
 *
 *  Created on: Dec 28, 2020
 *      Author: yerith-xavier
 */

#ifndef SRC_YERITH_ERP_3_0_SYSTEM_DAEMON_ENTITY_PAY_Group_HPP_
#define SRC_YERITH_ERP_3_0_SYSTEM_DAEMON_ENTITY_PAY_Group_HPP_


#include "src/include/yerith-erp-9-0-definition-oo-class-operators.hpp"


#include <QtCore/QString>


class _Employee;


class _PayGroup
{
public:

    YERITH_CLASS_OPERATORS

    double apply_an_Employee_PAYMENT(_Employee *anEmployee);

    static bool check___validity__OF_EMPLOYEE_Group_Appartenance(QString    employee_group_name,
                                                                 _Employee *anEmployee);


    double monthly_amount;

    double montly_taxes;

    QString authorized_site;

    QString _designation;

    uint montly_pay_date;
};


#endif //SRC_YERITH_ERP_3_0_SYSTEM_DAEMON_ENTITY_PAY_Group_HPP_
