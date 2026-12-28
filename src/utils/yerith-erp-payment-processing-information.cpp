/*
 * yerith-erp-payment-processing-information.cpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#include "yerith-erp-payment-processing-information.hpp"

#include "src/utils/yerith-erp-database-table-column.hpp"



//bool YerithERPPaymentProcessingInformation::update_supplier_account(int                 type_de_paiment,
//                                                                    YerithERPWindows   &allWindows)
//{
//    bool success_update_compte_fournisseur = false;
//
//
//    YerenSqlTableModel &fournisseursTableModel =
//                    allWindows.getSqlTableModel_fournisseurs();
//
//
//    QString fournisseursTableFilter =
//        QString("%1 = '%2'")
//            .arg(YerothDatabaseTableColumn::NOM_ENTREPRISE,
//                 _nom_entreprise);
//
//
//    fournisseursTableModel.yerithSetFilter_WITH_where_clause(fournisseursTableFilter);
//
//
//    int rows = fournisseursTableModel.easySelect("src/utils/yerith-erp-payment-processing-information.cpp", 42);
//
//
//    if (rows > 0)
//    {
//        QSqlRecord fournisseursRecord = fournisseursTableModel.record(0);
//
//        double compte_fournisseur =
//            GET_SQL_RECORD_DATA(fournisseursRecord,
//                                YerothDatabaseTableColumn::COMPTE_FOURNISSEUR).toDouble();
//
//
//        _nouveau_compte_fournisseur =
//                        compte_fournisseur + montant_paye(type_de_paiment);
//
//
//        fournisseursRecord
//            .setValue(YerothDatabaseTableColumn::COMPTE_FOURNISSEUR,
//                      _nouveau_compte_fournisseur);
//
//
//        success_update_compte_fournisseur =
//                        fournisseursTableModel.updateRecord(0,
//                        									fournisseursRecord,
//															"src/utils/yerith-erp-payment-processing-information.cpp",
//															63);
//
//        fournisseursTableModel.resetFilter();
//    }
//
//
//    return success_update_compte_fournisseur;
//}


//double YerithERPPaymentProcessingInformation::montant_paye(int type_de_paiement)
//{
//    if (YerothERPAlertUtils::ENCAISSEMENT_COMPTANT == _type_de_paiement ||
//            YerothERPAlertUtils::ENCAISSEMENT_CHEQUE == _type_de_paiement ||
//            YerothERPAlertUtils::ENCAISSEMENT_TELEPHONE == _type_de_paiement ||
//            YerothERPAlertUtils::ENCAISSEMENT_BANCAIRE == _type_de_paiement ||
//            YerothERPAlertUtils::ENCAISSEMENT_VIREMENT_BANCAIRE == _type_de_paiement ||
//            YerothERPAlertUtils::ENCAISSEMENT_CHARGE_FINANCIERE_ANNULE == _type_de_paiement)
//    {
//        return (_montant_paye < 0) ? qFabs(_montant_paye) : _montant_paye;
//    }
//
//    return (_montant_paye < 0) ? _montant_paye : (-1 * _montant_paye);
//}


//bool YerithERPPaymentProcessingInformation::
//        save_Human_RESOURCE_payment_info_record(bool is_supplier_payment /* = false */,
//                                                QString Receiver_OF_money_WHEN_processed /* = YerothERPAlertUtils::EMPTY_STRING*/)
//{
//    YerithERPWindows *_allWindows = YerothERPAlertUtils::getAllWindows();
//
//    if (0 == _allWindows)
//    {
//        return false;
//    }
//
//    bool successPaiementsInsert = true;
//
//
//
//    _database_object->start_db_transaction();
//
//
//    YerenSqlTableModel &paiementsSqlTableModel =
//            _allWindows->getSqlTableModel_paiements();
//
//
//    QSqlRecord paiementsRecord = paiementsSqlTableModel.record();
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::IS_PAYEMENT_HR_HR,
//                             true);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::DATE_PAIEMENT,
//                             GET_CURRENT_DATE);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::HEURE_PAIEMENT,
//                             CURRENT_TIME);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOM_ENTREPRISE,
//                             _nom_entreprise);
//
//
//
//    QString ENCAISSEUR_DU_payement_NOM_complet;
//
//
//    if (Receiver_OF_money_WHEN_processed.isEmpty())
//    {
//        YerithPOSUser *aUser = _allWindows->getUser();
//
//        if (0 != aUser)
//        {
//            ENCAISSEUR_DU_payement_NOM_complet = aUser->nom_complet();
//        }
//        else
//        {
//            ENCAISSEUR_DU_payement_NOM_complet = QObject::tr("inconnu(e)");
//        }
//    }
//    else
//    {
//        ENCAISSEUR_DU_payement_NOM_complet =
//            Receiver_OF_money_WHEN_processed;
//    }
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOM_ENCAISSEUR,
//                             ENCAISSEUR_DU_payement_NOM_complet);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::TYPE_DE_PAIEMENT,
//                             _type_de_paiement);
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::MONTANT_PAYE,
//                             montant_paye(_type_de_paiement));
//
//
//    paiementsRecord
//        .setValue(YerothDatabaseTableColumn::INTITULE_DU_COMPTE_BANCAIRE,
//                 _paiement_intitule_compte_bancaire);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOTES, _NOTES);
//
//
//    int IDforReceipt = YerithERPWindows::getNextIdSqlTableModel_paiements();
//
//
//    QString referenceRecuPaiementClient =
//                YerothERPAlertUtils::GET_REFERENCE_RECU_PAIEMENT_CLIENT(QString::number(IDforReceipt));
//
//
//    paiementsRecord
//        .setValue(YerothDatabaseTableColumn::REFERENCE_RECU_PAIEMENT_CLIENT,
//                 referenceRecuPaiementClient);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::DESIGNATION,
//                             _designation);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::LOCALISATION,
//                             YerithERPConfig::THIS_SITE_LOCALISATION_NAME);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::REFERENCE, _reference);
//
//
//    if (is_supplier_payment)
//    {
//        successPaiementsInsert = successPaiementsInsert &&
//                                 update_supplier_account(_type_de_paiement, *_allWindows);
//
//
//        paiementsRecord.setValue(YerothDatabaseTableColumn::COMPTE_FOURNISSEUR,
//                                 _nouveau_compte_fournisseur);
//
//
//        if (!_paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE.isEmpty())
//        {
//            paiementsRecord.setValue(YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
//                                     _paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE);
//
//            YerothERPAlertUtils::UPDATE_LIGNE_BUDGETAIRE(0,
//                                                 _montant_paye,
//                                                 true,
//                                                 _paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE);
//        }
//    }
//    else
//    {
//        paiementsRecord
//            .setValue(YerothDatabaseTableColumn::COMPTE_CLIENT_PROGRAMME_DE_FIDELITE_CLIENTS,
//                      _nouveau_compteClient_PROGRAMME_DE_FIDELITE_CLIENTS);
//
//        paiementsRecord.setValue(YerothDatabaseTableColumn::COMPTE_CLIENT,
//                                 _nouveau_compte_client);
//
////        if (!_paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE.isEmpty())
////        {
////            QDEBUG_STRING_OUTPUT_2_N("REMOVE for update_supplier_account _nouveau_compte_client", _montant_paye);
//
////            YerothERPAlertUtils::UPDATE_LIGNE_BUDGETAIRE(0,
////                                                 _montant_paye,
////                                                 true,
////                                                 _paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE);
////        }
//    }
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::ID, IDforReceipt);
//
//
//    successPaiementsInsert = successPaiementsInsert &&
//                             paiementsSqlTableModel.insertNewRecord(paiementsRecord,
//                            		 	 	 	 	 	 	 	 	0,
//																	"src/utils/yerith-erp-payment-processing-information.cpp",
//																	210,
//																	_reference);
//
//
//    if (successPaiementsInsert)
//    {
//        _database_object->commit_db_transaction();
//    }
//    else
//    {
//        _database_object->rollback_db_transaction();
//    }
//
//    return successPaiementsInsert;
//}


//bool YerithERPPaymentProcessingInformation::
//        save_payment_info_record(bool is_supplier_payment /* = false */,
//                                 QString Receiver_OF_money_WHEN_processed /* = YerothERPAlertUtils::EMPTY_STRING*/)
//{
//    YerithERPWindows *_allWindows = YerothERPAlertUtils::getAllWindows();
//
//    if (0 == _allWindows)
//    {
//        return false;
//    }
//
//    bool successPaiementsInsert = true;
//
//
//
//    _database_object->start_db_transaction();
//
//
//    YerenSqlTableModel &paiementsSqlTableModel =
//            _allWindows->getSqlTableModel_paiements();
//
//
//    QSqlRecord paiementsRecord = paiementsSqlTableModel.record();
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::IS_PAYEMENT_HR_HR,
//                             false);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::DATE_PAIEMENT,
//                             GET_CURRENT_DATE);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::HEURE_PAIEMENT,
//                             CURRENT_TIME);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOM_ENTREPRISE,
//                             _nom_entreprise);
//
//
//
//    QString ENCAISSEUR_DU_payement_NOM_complet;
//
//
//    if (Receiver_OF_money_WHEN_processed.isEmpty())
//    {
//        YerithPOSUser *aUser = _allWindows->getUser();
//
//        if (0 != aUser)
//        {
//            ENCAISSEUR_DU_payement_NOM_complet = aUser->nom_complet();
//        }
//        else
//        {
//            ENCAISSEUR_DU_payement_NOM_complet = QObject::tr("inconnu(e)");
//        }
//    }
//    else
//    {
//        ENCAISSEUR_DU_payement_NOM_complet =
//            Receiver_OF_money_WHEN_processed;
//    }
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOM_ENCAISSEUR,
//                             ENCAISSEUR_DU_payement_NOM_complet);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::TYPE_DE_PAIEMENT,
//                             _type_de_paiement);
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::MONTANT_PAYE,
//                             montant_paye(_type_de_paiement));
//
//
//    paiementsRecord
//        .setValue(YerothDatabaseTableColumn::INTITULE_DU_COMPTE_BANCAIRE,
//                 _paiement_intitule_compte_bancaire);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::NOTES, _NOTES);
//
//
//    int IDforReceipt = YerithERPWindows::getNextIdSqlTableModel_paiements();
//
//
//    QString referenceRecuPaiementClient =
//                YerothERPAlertUtils::GET_REFERENCE_RECU_PAIEMENT_CLIENT(QString::number(IDforReceipt));
//
//
//    paiementsRecord
//        .setValue(YerothDatabaseTableColumn::REFERENCE_RECU_PAIEMENT_CLIENT,
//                 referenceRecuPaiementClient);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::DESIGNATION,
//                             _designation);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::LOCALISATION,
//                             YerithERPConfig::THIS_SITE_LOCALISATION_NAME);
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::REFERENCE, _reference);
//
//
//    if (is_supplier_payment)
//    {
//        successPaiementsInsert = successPaiementsInsert &&
//                                 update_supplier_account(_type_de_paiement, *_allWindows);
//
//
//        paiementsRecord.setValue(YerothDatabaseTableColumn::COMPTE_FOURNISSEUR,
//                                 _nouveau_compte_fournisseur);
//
//
//        if (!_paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE.isEmpty())
//        {
//            paiementsRecord.setValue(YerothDatabaseTableColumn::INTITULE_DE_LA_ligne_budgetaire,
//                                     _paiement_INTITULE_DE_LA_LIGNE_BUDGETAIRE);
//        }
//    }
//    else
//    {
//        paiementsRecord
//            .setValue(YerothDatabaseTableColumn::COMPTE_CLIENT_PROGRAMME_DE_FIDELITE_CLIENTS,
//                      _nouveau_compteClient_PROGRAMME_DE_FIDELITE_CLIENTS);
//
//        paiementsRecord.setValue(YerothDatabaseTableColumn::COMPTE_CLIENT,
//                                 _nouveau_compte_client);
//    }
//
//
//    paiementsRecord.setValue(YerothDatabaseTableColumn::ID, IDforReceipt);
//
//
//    successPaiementsInsert = successPaiementsInsert &&
//                             paiementsSqlTableModel.insertNewRecord(paiementsRecord,
//                            		 	 	 	 	 	 	 	 	0,
//																	"src/utils/yerith-erp-payment-processing-information.cpp",
//																	210,
//																	_reference);
//
//
//    if (successPaiementsInsert)
//    {
//        _database_object->commit_db_transaction();
//    }
//    else
//    {
//        _database_object->rollback_db_transaction();
//    }
//
//    return successPaiementsInsert;
//}
