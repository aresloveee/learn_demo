
USE MedicineInventoryDB;
GO

SET QUOTED_IDENTIFIER ON;
GO

SET DATEFORMAT ymd;
GO

/* ============================================================================
   三、常见查询操作
   ============================================================================ */

-- 3.1 药品库存总览
SELECT DrugCode AS 药品编码,
       DrugName AS 药品名称,
       CategoryName AS 分类,
       Specification AS 规格,
       Unit AS 单位,
       StockQuantity AS 库存数量,
       MinStock AS 最低库存,
       StockStatus AS 库存状态
FROM dbo.vw_DrugStock
ORDER BY DrugCode;
GO

-- 3.2 入库明细查询
SELECT InboundNo AS 入库单号,
       CONVERT(VARCHAR(10), InboundDate, 120) AS 入库日期,
       SupplierName AS 供应商,
       DrugName AS 药品名称,
       BatchNo AS 批号,
       Quantity AS 数量,
       PurchasePrice AS 进价,
       Amount AS 金额
FROM dbo.vw_InboundDetail
ORDER BY InboundDate, InboundNo, DrugName;
GO

-- 3.3 出库明细查询
SELECT OutboundNo AS 出库单号,
       CONVERT(VARCHAR(10), OutboundDate, 120) AS 出库日期,
       Receiver AS 领用部门,
       DrugName AS 药品名称,
       BatchNo AS 批号,
       Quantity AS 数量,
       Amount AS 金额
FROM dbo.vw_OutboundDetail
ORDER BY OutboundDate, OutboundNo, DrugName;
GO

-- 3.4 库存预警查询
SELECT DrugCode AS 药品编码,
       DrugName AS 药品名称,
       StockQuantity AS 库存数量,
       MinStock AS 最低库存,
       Shortage AS 缺货数量,
       StockStatus AS 状态
FROM dbo.vw_StockWarning
ORDER BY Shortage DESC, DrugCode;
GO

-- 3.5 近效期药品查询（90 天内到期）
SELECT DrugCode AS 药品编码,
       DrugName AS 药品名称,
       BatchNo AS 批号,
       Quantity AS 库存数量,
       ProductionDate AS 生产日期,
       ExpiryDate AS 有效期,
       DaysLeft AS 剩余天数
FROM dbo.vw_NearExpiryStock
ORDER BY ExpiryDate, DrugCode;
GO

-- 3.6 按分类统计库存
SELECT c.CategoryName AS 药品分类,
       COUNT(DISTINCT d.DrugID) AS 品种数,
       SUM(ISNULL(s.Quantity, 0)) AS 库存总量,
       CONVERT(DECIMAL(14,2), SUM(ISNULL(s.Quantity, 0) * ISNULL(d.PurchasePrice, 0))) AS 库存金额
FROM dbo.Category c
LEFT JOIN dbo.Drug d ON c.CategoryID = d.CategoryID
LEFT JOIN dbo.Stock s ON d.DrugID = s.DrugID
GROUP BY c.CategoryID, c.CategoryName
ORDER BY c.CategoryID;
GO

-- 3.7 统计供货金额超过 2000 元的供应商
SELECT s.SupplierName AS 供应商,
       COUNT(DISTINCT i.InboundID) AS 入库单数,
       CONVERT(DECIMAL(14,2), SUM(di.Quantity * di.PurchasePrice)) AS 供货金额
FROM dbo.Supplier s
INNER JOIN dbo.Inbound i ON s.SupplierID = i.SupplierID
INNER JOIN dbo.InboundDetail di ON i.InboundID = di.InboundID
GROUP BY s.SupplierID, s.SupplierName
HAVING SUM(di.Quantity * di.PurchasePrice) > 2000
ORDER BY SUM(di.Quantity * di.PurchasePrice) DESC;
GO

-- 3.8 查询库存数量低于全部药品平均库存的药品（子查询示例）
SELECT DrugCode AS 药品编码,
       DrugName AS 药品名称,
       StockQuantity AS 库存数量
FROM dbo.vw_DrugStock
WHERE StockQuantity <
(
    SELECT AVG(StockQuantity) FROM dbo.vw_DrugStock
)
ORDER BY StockQuantity, DrugCode;
GO
