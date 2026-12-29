/*
 * yerith-erp-9-0-system-daemon-runtime-pay.hpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#ifndef YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP_
#define YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP_


#include "src/include/yerith-erp-9-0-system-daemon-abstract-entity.hpp"

#include "yerith-erp-9-0-system-daemon-database.hpp"

class YerothERPDatabase;
class _Employee;
class _PayGroup;


class YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP : public YERITH_ERP_SYSTEM_DAEMON_ABSTRACT_ENTITY
{
    Q_OBJECT

public:

    YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP(YerothERPDatabase *database_object);

    ~YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP();



    static int getNextIdFromTable(const QString &tableName);


    static inline int getNextIdSqlTableModel_paiements()
    {
        return YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP::getNextIdFromTable(YerothERPDatabase::PAIEMENTS);
    }


    static YerithSqlTableModel &getSqlTableModel_lignes_budgetaires();

    static YerithSqlTableModel &getSqlTableModel_paiements();

    static YerithSqlTableModel &getSqlTableModel_fournisseurs();



public slots:

    void do_payments_to_employee();


protected:

    _PayGroup *create_a_pay_group(QString a_pay_group_name);



    bool calculer___salaire__DES___Employes();

    void naviguer___SUR__TOUS___DES___groupes_demployes();

    void naviguer___SUR__TOUS___DES___employes();


    QString _DIRECTORY_FULL_PATH_FOLDER_FOR_SUPPLIER_PAYMENT;


public:

    static YerothERPDatabase *_database_object;


    QSet<QString> groupe_de_payes;

    QSet<_Employee *> set_of_employee;


    QMap<QString, _PayGroup *> paygroupname__TO__paygroupInstance;


    QMap<QString, QString> _groupe_demploye__TO__groupe_de_paye;

    QMap<QString, QString> _nom_entreprise__TO__groupe_demploye;



    static YerithSqlTableModel *_tableModel_ligne_budgetaire;

    static YerithSqlTableModel *_tableModel_historique_paiements;

    static YerithSqlTableModel *_tableModel_fournisseurs;

};

#endif /* YERITH_ERP_3_0_SYSTEM_DAEMON_RUNTIME_PAY_HPP_ */
