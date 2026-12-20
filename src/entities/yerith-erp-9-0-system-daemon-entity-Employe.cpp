/*
 * yerith-erp-9-0-system-daemon-entity-Employe.cpp
 *
 *  Created on: Dec 28, 2020
 *      Author: yerith-xavier
 */


#include "src/entities/yerith-erp-9-0-system-daemon-entity-Employe.hpp"

#include "src/entities/yerith-erp-9-0-system-daemon-entity-Pay_Group.hpp"

#include "src/utils/yerith-erp-9-0-system-daemon-utils.hpp"


double _Employee::get_salary_for_today()
{
    double employee_Salary = 0.0;

    QMapIterator<QString, double> it(groupe_dun_employe__TO__payments);

    while (it.hasNext())
    {
        it.next();

        if (_PayGroup::check___validity__OF_EMPLOYEE_Group_Appartenance(it.key(), this))
        {
//            QDEBUG_STRING_OUTPUT_2_N("_Employee::get_salary_for_today; it.value()", it.value());
            employee_Salary += it.value();
        }
        else
        {
            QDEBUG_STRING_OUTPUT_2("_PayGroup::check___validity__OF_EMPLOYEE_Group_Appartenance is FALSE",
                                    QString("Employee: %1").arg(_nom_entreprise));
        }
    }

//    QDEBUG_STRING_OUTPUT_2_N("_Employee::get_salary_for_today", employee_Salary);

    return employee_Salary;
}


void _Employee::set__Employee_GROUP(QString groupes_dun_employe)
{
    _groupe_dun_employe = groupes_dun_employe;


    QString a___groupes_dun_employe = _groupe_dun_employe;

    _groupe_dun_employe__LIST = a___groupes_dun_employe.split("*", Qt::SkipEmptyParts);
}


bool _Employee::yri_set_contains(QSet<_Employee *> &_set_of_employee, _Employee *anEmployee)
{
    if (0 == anEmployee)
    {
        return false;
    }

    _Employee *first_Employee = 0;

    QSetIterator<_Employee *> an_Employee_iterator(_set_of_employee);

    while (an_Employee_iterator.hasNext())
    {
        first_Employee = an_Employee_iterator.next();

        if (0 != first_Employee)
        {
            if (first_Employee->_nom_entreprise == anEmployee->_nom_entreprise)
            {
                return true;
            }
        }
    }

    return false;
}


