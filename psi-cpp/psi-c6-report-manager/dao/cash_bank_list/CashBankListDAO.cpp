#include "stdafx.h"
#include "CashBankListDAO.h"
#include "CashBankListMapper.h"
#include <sstream>
#include <fstream>
#include <iostream>

uint64_t CashBankListDAO::count(const CashBankListQuery::Wrapper& query)
{
    SqlParams params;
    std::stringstream sql;

    sql << "SELECT COUNT(*) FROM ("
        // 1. allot转入流水
        "(SELECT DISTINCT CONCAT(a.id, '_allot_in_', allot.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN allot_info ai ON ai.tat = a.id "
        "LEFT JOIN allot ON allot.id = ai.pid AND allot.id IS NOT NULL "
        "LEFT JOIN frame f_allot ON allot.frame = f_allot.id "
        "LEFT JOIN user u_allot ON allot.user = u_allot.id "
        "WHERE allot.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->startTime) { 
        sql << "AND allot.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND allot.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) {
        sql << "AND allot.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户/供应商条件
    if (query->customer || query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 2. allot转出流水
        "(SELECT DISTINCT CONCAT(a.id, '_allot_out_', allot.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN allot_info ai ON ai.account = a.id "
        "LEFT JOIN allot ON allot.id = ai.pid AND allot.id IS NOT NULL "
        "LEFT JOIN frame f_allot ON allot.frame = f_allot.id "
        "LEFT JOIN user u_allot ON allot.user = u_allot.id "
        "WHERE allot.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND allot.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND allot.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) {
        sql << "AND allot.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户/供应商条
    if (query->customer || query->supplier) {
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 3. bre表
        "(SELECT DISTINCT CONCAT(a.id, '_bre_', bre.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN bre ON bre.account = a.id AND bre.id IS NOT NULL "
        "LEFT JOIN supplier s_bre ON bre.supplier = s_bre.id "
        "LEFT JOIN frame f_bre ON bre.frame = f_bre.id "
        "LEFT JOIN user u_bre ON bre.user = u_bre.id "
        "WHERE bre.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) {
        sql << "AND bre.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND bre.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND bre.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND bre.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户条件
    if (query->customer) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 4. ice表
        "(SELECT DISTINCT CONCAT(a.id, '_ice_', ice.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN ice ON ice.account = a.id AND ice.id IS NOT NULL "
        "LEFT JOIN customer c_ice ON ice.customer = c_ice.id "
        "LEFT JOIN frame f_ice ON ice.frame = f_ice.id "
        "LEFT JOIN user u_ice ON ice.user = u_ice.id "
        "WHERE ice.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->customer) {
        sql << "AND ice.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND ice.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND ice.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND ice.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 供应商条件
    if (query->supplier) { 
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 5. imy表
        "(SELECT DISTINCT CONCAT(a.id, '_imy_', imy.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN imy_info ii ON ii.account = a.id "
        "LEFT JOIN imy ON imy.id = ii.pid AND imy.id IS NOT NULL "
        "LEFT JOIN customer c_imy ON imy.customer = c_imy.id "
        "LEFT JOIN frame f_imy ON imy.frame = f_imy.id "
        "LEFT JOIN user u_imy ON imy.user = u_imy.id "
        "WHERE imy.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->customer) {
        sql << "AND imy.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) {
        sql << "AND imy.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND imy.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) { 
        sql << "AND imy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 供应商条件
    if (query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 6. sell表
        "(SELECT DISTINCT CONCAT(a.id, '_sell_', sell.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN sell ON sell.account = a.id AND sell.id IS NOT NULL "
        "LEFT JOIN customer c_sell ON sell.customer = c_sell.id "
        "LEFT JOIN frame f_sell ON sell.frame = f_sell.id "
        "LEFT JOIN user u_sell ON sell.user = u_sell.id "
        "WHERE sell.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->customer) {
        sql << "AND sell.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) {
        sql << "AND sell.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND sell.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) {
        sql << "AND sell.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    // 供应商条件
    if (query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 7. sre表
        "(SELECT DISTINCT CONCAT(a.id, '_sre_', sre.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN sre ON sre.account = a.id AND sre.id IS NOT NULL "
        "LEFT JOIN customer c_sre ON sre.customer = c_sre.id "
        "LEFT JOIN frame f_sre ON sre.frame = f_sre.id "
        "LEFT JOIN user u_sre ON sre.user = u_sre.id "
        "WHERE sre.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->customer) {
        sql << "AND sre.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) {
        sql << "AND sre.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND sre.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) {
        sql << "AND sre.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    // 供应商条件
    if (query->supplier) { 
        sql << "AND 1 = 0 "; }
    sql << ") "
        "UNION ALL "
        // 8. oce表
        "(SELECT DISTINCT CONCAT(a.id, '_oce_', oce.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN oce ON oce.account = a.id AND oce.id IS NOT NULL "
        "LEFT JOIN supplier s_oce ON oce.supplier = s_oce.id "
        "LEFT JOIN frame f_oce ON oce.frame = f_oce.id "
        "LEFT JOIN user u_oce ON oce.user = u_oce.id "
        "WHERE oce.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->supplier) { 
        sql << "AND oce.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND oce.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND oce.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) {
        sql << "AND oce.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户条件
    if (query->customer) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 9. omy表
        "(SELECT DISTINCT CONCAT(a.id, '_omy_', omy.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN omy_info oi ON oi.account = a.id "
        "LEFT JOIN omy ON omy.id = oi.pid AND omy.id IS NOT NULL "
        "LEFT JOIN supplier s_omy ON omy.supplier = s_omy.id "
        "LEFT JOIN frame f_omy ON omy.frame = f_omy.id "
        "LEFT JOIN user u_omy ON omy.user = u_omy.id "
        "WHERE omy.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->supplier) { 
        sql << "AND omy.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }
    if (query->startTime) {
        sql << "AND omy.time >= ? "; 
    SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND omy.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) {
        sql << "AND omy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户条件
    if (query->customer) { 
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 10. buy表
        "(SELECT DISTINCT CONCAT(a.id, '_buy_', buy.id) AS unique_id "
        "FROM account a "
        "LEFT JOIN buy ON buy.account = a.id AND buy.id IS NOT NULL "
        "LEFT JOIN supplier s_buy ON buy.supplier = s_buy.id "
        "LEFT JOIN frame f_buy ON buy.frame = f_buy.id "
        "LEFT JOIN user u_buy ON buy.user = u_buy.id "
        "WHERE buy.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) { 
        sql << "AND buy.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue("")); 
    }
    if (query->startTime) {
        sql << "AND buy.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) {
        sql << "AND buy.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) {
        sql << "AND buy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户条件
    if (query->customer) {
        sql << "AND 1 = 0 ";
    }
    sql << ")) AS sub_query";

    return getSqlSession()->executeQueryNumerical(sql.str(), params);
}

std::list<CashBankListViewDO> CashBankListDAO::selectWithPage(const CashBankListQuery::Wrapper& query)
{
    SqlParams params;
    std::stringstream sql;

    sql << "SELECT "
        "accountName, "
        "type, "
        "frame, "
        "businessEntity, "
        "time, "
        "number, "
        "income, "
        "outcome, "
        "initial + "
        "SUM(income) OVER (PARTITION BY accountId ORDER BY "
        "CASE WHEN time IS NOT NULL THEN time ELSE '1970-01-01 00:00:00' END ASC, number ASC) - "
        "SUM(outcome) OVER (PARTITION BY accountId ORDER BY "
        "CASE WHEN time IS NOT NULL THEN time ELSE '1970-01-01 00:00:00' END ASC, number ASC) AS balance, "
        "user, "
        "data, "
        "SUM(income) OVER (PARTITION BY accountId) AS accountTotalIncome, "
        "SUM(outcome) OVER (PARTITION BY accountId) AS accountTotalOutcome, "
        "initial "
        "FROM ("
        // 1. allot转入流水
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'allot') AS type, "
        "f_allot.name AS frame, "
        "(SELECT name FROM account WHERE id = ai.account) AS businessEntity, "
        "allot.time AS time, "
        "allot.number AS number, "
        "allot.total AS income, "
        "0 AS outcome, "
        "u_allot.name AS user, "
        "allot.data AS data, "
        "a.initial AS initial "  
        "FROM account a "
        "LEFT JOIN allot_info ai ON ai.tat = a.id "
        "LEFT JOIN allot ON allot.id = ai.pid AND allot.id IS NOT NULL "
        "LEFT JOIN frame f_allot ON allot.frame = f_allot.id "
        "LEFT JOIN user u_allot ON allot.user = u_allot.id "
        "WHERE allot.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND allot.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND allot.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND allot.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 客户/供应商条件
    if (query->customer || query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 2. allot转出流水
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'allot') AS type, "
        "f_allot.name AS frame, "
        "(SELECT name FROM account WHERE id = ai.tat) AS businessEntity, "
        "allot.time AS time, "
        "allot.number AS number, "
        "0 AS income, "
        "allot.total AS outcome, "
        "u_allot.name AS user, "
        "allot.data AS data, "
        "a.initial AS initial " 
        "FROM account a "
        "LEFT JOIN allot_info ai ON ai.account = a.id "
        "LEFT JOIN allot ON allot.id = ai.pid AND allot.id IS NOT NULL "
        "LEFT JOIN frame f_allot ON allot.frame = f_allot.id "
        "LEFT JOIN user u_allot ON allot.user = u_allot.id "
        "WHERE allot.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND allot.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND allot.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND allot.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    // 客户/供应商条件
    if (query->customer || query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 3. bre表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'bre') AS type, "
        "f_bre.name AS frame, "
        "s_bre.name AS businessEntity, "
        "bre.time AS time, "
        "bre.number AS number, "
        "bre.actual AS income, "
        "0 AS outcome, "
        "u_bre.name AS user, "
        "bre.data AS data, "
        "a.initial AS initial "  
        "FROM account a "
        "LEFT JOIN bre ON bre.account = a.id AND bre.id IS NOT NULL "
        "LEFT JOIN supplier s_bre ON bre.supplier = s_bre.id "
        "LEFT JOIN frame f_bre ON bre.frame = f_bre.id "
        "LEFT JOIN user u_bre ON bre.user = u_bre.id "
        "WHERE bre.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) { 
        sql << "AND bre.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }
    if (query->startTime) { 
        sql << "AND bre.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) { 
        sql << "AND bre.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND bre.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    // 客户条件
    if (query->customer) { 
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 4. ice表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'ice') AS type, "
        "f_ice.name AS frame, "
        "c_ice.name AS businessEntity, "
        "ice.time AS time, "
        "ice.number AS number, "
        "ice.actual AS income, "
        "0 AS outcome, "
        "u_ice.name AS user, "
        "ice.data AS data, "
        "a.initial AS initial " 
        "FROM account a "
        "LEFT JOIN ice ON ice.account = a.id AND ice.id IS NOT NULL "
        "LEFT JOIN customer c_ice ON ice.customer = c_ice.id "
        "LEFT JOIN frame f_ice ON ice.frame = f_ice.id "
        "LEFT JOIN user u_ice ON ice.user = u_ice.id "
        "WHERE ice.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->customer) { 
        sql << "AND ice.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND ice.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND ice.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND ice.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    // 供应商条件
    if (query->supplier) { 
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 5. imy表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'imy') AS type, "
        "f_imy.name AS frame, "
        "c_imy.name AS businessEntity, "
        "imy.time AS time, "
        "imy.number AS number, "
        "imy.total AS income, "
        "0 AS outcome, "
        "u_imy.name AS user, "
        "imy.data AS data, "
        "a.initial AS initial "
        "FROM account a "
        "LEFT JOIN imy_info ii ON ii.account = a.id "
        "LEFT JOIN imy ON imy.id = ii.pid AND imy.id IS NOT NULL "
        "LEFT JOIN customer c_imy ON imy.customer = c_imy.id "
        "LEFT JOIN frame f_imy ON imy.frame = f_imy.id "
        "LEFT JOIN user u_imy ON imy.user = u_imy.id "
        "WHERE imy.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->customer) {
        sql << "AND imy.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue(""));
    }
    if (query->startTime) { 
        sql << "AND imy.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) {
        sql << "AND imy.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) { 
        sql << "AND imy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    if (query->supplier) {
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 6. sell表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'sell') AS type, "
        "f_sell.name AS frame, "
        "c_sell.name AS businessEntity, "
        "sell.time AS time, "
        "sell.number AS number, "
        "sell.actual AS income, "
        "0 AS outcome, "
        "u_sell.name AS user, "
        "sell.data AS data, "
        "a.initial AS initial " 
        "FROM account a "
        "LEFT JOIN sell ON sell.account = a.id AND sell.id IS NOT NULL "
        "LEFT JOIN customer c_sell ON sell.customer = c_sell.id "
        "LEFT JOIN frame f_sell ON sell.frame = f_sell.id "
        "LEFT JOIN user u_sell ON sell.user = u_sell.id "
        "WHERE sell.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue("")); 
    }
    if (query->customer) { 
        sql << "AND sell.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) {
        sql << "AND sell.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND sell.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) { 
        sql << "AND sell.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    if (query->supplier) {
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 7. sre表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'sre') AS type, "
        "f_sre.name AS frame, "
        "c_sre.name AS businessEntity, "
        "sre.time AS time, "
        "sre.number AS number, "
        "0 AS income, "
        "sre.actual AS outcome, "
        "u_sre.name AS user, "
        "sre.data AS data, "
        "a.initial AS initial "  
        "FROM account a "
        "LEFT JOIN sre ON sre.account = a.id AND sre.id IS NOT NULL "
        "LEFT JOIN customer c_sre ON sre.customer = c_sre.id "
        "LEFT JOIN frame f_sre ON sre.frame = f_sre.id "
        "LEFT JOIN user u_sre ON sre.user = u_sre.id "
        "WHERE sre.id IS NOT NULL ";
    if (query->accountName) {
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->customer) { 
        sql << "AND sre.customer = (SELECT id FROM customer WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->customer.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND sre.time >= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND sre.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) { 
        sql << "AND sre.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue("")); 
    }
    if (query->supplier) { 
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        "UNION ALL "
        // 8. oce表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'oce') AS type, "
        "f_oce.name AS frame, "
        "s_oce.name AS businessEntity, "
        "oce.time AS time, "
        "oce.number AS number, "
        "0 AS income, "
        "oce.actual AS outcome, "
        "u_oce.name AS user, "
        "oce.data AS data, "
        "a.initial AS initial "  
        "FROM account a "
        "LEFT JOIN oce ON oce.account = a.id AND oce.id IS NOT NULL "
        "LEFT JOIN supplier s_oce ON oce.supplier = s_oce.id "
        "LEFT JOIN frame f_oce ON oce.frame = f_oce.id "
        "LEFT JOIN user u_oce ON oce.user = u_oce.id "
        "WHERE oce.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) { 
        sql << "AND oce.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue(""));
    }
    if (query->startTime) { 
        sql << "AND oce.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND oce.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) {
        sql << "AND oce.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    if (query->customer) {
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 9. omy表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'omy') AS type, "
        "f_omy.name AS frame, "
        "s_omy.name AS businessEntity, "
        "omy.time AS time, "
        "omy.number AS number, "
        "0 AS income, "
        "omy.total AS outcome, "
        "u_omy.name AS user, "
        "omy.data AS data, "
        "a.initial AS initial "  // 移除分支内的总收支计算
        "FROM account a "
        "LEFT JOIN omy_info oi ON oi.account = a.id "
        "LEFT JOIN omy ON omy.id = oi.pid AND omy.id IS NOT NULL "
        "LEFT JOIN supplier s_omy ON omy.supplier = s_omy.id "
        "LEFT JOIN frame f_omy ON omy.frame = f_omy.id "
        "LEFT JOIN user u_omy ON omy.user = u_omy.id "
        "WHERE omy.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) { 
        sql << "AND omy.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND omy.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue("")); 
    }
    if (query->endTime) {
        sql << "AND omy.time <= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue(""));
    }
    if (query->user) { 
        sql << "AND omy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    if (query->customer) {
        sql << "AND 1 = 0 ";
    }
    sql << ") "
        "UNION ALL "
        // 10. buy表
        "(SELECT "
        "a.id AS accountId, "
        "a.name AS accountName, "
        "(SELECT TABLE_COMMENT FROM INFORMATION_SCHEMA.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'buy') AS type, "
        "f_buy.name AS frame, "
        "s_buy.name AS businessEntity, "
        "buy.time AS time, "
        "buy.number AS number, "
        "0 AS income, "
        "buy.actual AS outcome, "
        "u_buy.name AS user, "
        "buy.data AS data, "
        "a.initial AS initial " 
        "FROM account a "
        "LEFT JOIN buy ON buy.account = a.id AND buy.id IS NOT NULL "
        "LEFT JOIN supplier s_buy ON buy.supplier = s_buy.id "
        "LEFT JOIN frame f_buy ON buy.frame = f_buy.id "
        "LEFT JOIN user u_buy ON buy.user = u_buy.id "
        "WHERE buy.id IS NOT NULL ";
    if (query->accountName) { 
        sql << "AND a.name = ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->accountName.getValue(""));
    }
    if (query->supplier) { 
        sql << "AND buy.supplier = (SELECT id FROM supplier WHERE name = ? LIMIT 1) "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->supplier.getValue("")); 
    }
    if (query->startTime) { 
        sql << "AND buy.time >= ? ";
        SQLPARAMS_PUSH(params, "s", std::string, query->startTime.getValue(""));
    }
    if (query->endTime) { 
        sql << "AND buy.time <= ? "; 
        SQLPARAMS_PUSH(params, "s", std::string, query->endTime.getValue("")); 
    }
    if (query->user) {
        sql << "AND buy.user = (SELECT id FROM user WHERE name = ? LIMIT 1) ";
        SQLPARAMS_PUSH(params, "s", std::string, query->user.getValue(""));
    }
    if (query->customer) {
        sql << "AND 1 = 0 "; 
    }
    sql << ") "
        ") AS all_flows "
        "ORDER BY accountName ASC, time ASC, number ASC "
        "LIMIT " << (query->pageIndex - 1) * query->pageSize << "," << query->pageSize;

    return getSqlSession()->executeQuery<CashBankListViewDO>(
        sql.str(),
        CashBankListMapper(),
        params
    );
}