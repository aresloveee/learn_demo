
USE MedicineInventoryDB;
GO

SET QUOTED_IDENTIFIER ON;
GO

SET DATEFORMAT ymd;
GO

/* ============================================================================
   二、模拟数据录入
   ============================================================================ */

-- 2.1 药品分类
INSERT INTO dbo.Category (CategoryName, Description) VALUES
(N'抗生素类', N'用于抗感染治疗的药品'),
(N'解热镇痛类', N'用于解热、镇痛、抗炎的药品'),
(N'心血管类', N'用于高血压、糖尿病等慢性病治疗的药品'),
(N'消化系统类', N'用于胃肠道疾病治疗的药品'),
(N'外用消毒类', N'用于皮肤消毒的外用药品'),
(N'维生素类', N'用于维生素补充的药品');
GO

-- 2.2 供应商
INSERT INTO dbo.Supplier (SupplierName, ContactPerson, Phone, Address) VALUES
(N'华东医药股份有限公司', N'陈建国', '0571-88886666', N'杭州市拱墅区莫干山路'),
(N'浙江康恩贝制药股份有限公司', N'刘敏', '0571-88887777', N'杭州市滨江区江南大道'),
(N'国药控股浙江有限公司', N'赵立新', '0571-88889999', N'杭州市上城区望江路'),
(N'杭州民生药业有限公司', N'王敏', '0571-88880000', N'杭州市余杭区闲林街道');
GO

-- 2.3 系统用户
INSERT INTO dbo.SysUser (UserName, LoginPassword, RealName, UserRole, Phone) VALUES
(N'admin',       N'admin123',  N'孙浩', N'系统管理员', '13800000001'),
(N'warehouse01', N'wh123456',  N'张伟', N'仓库管理员', '13800000002'),
(N'buyer01',     N'buy123456', N'李娜', N'采购员',     '13800000003');
GO

-- 2.4 药品
INSERT INTO dbo.Drug
    (DrugCode, DrugName, CategoryID, Specification, Unit, Manufacturer,
     PurchasePrice, RetailPrice, MinStock, MaxStock, Status)
VALUES
('YP001', N'阿莫西林胶囊',           1, N'0.25g*24粒/盒',   N'盒', N'华北制药股份有限公司',             8.50, 12.80, 100, 500, N'正常'),
('YP002', N'布洛芬缓释胶囊',         2, N'0.3g*20粒/盒',    N'盒', N'中美天津史克制药有限公司',         6.00,  9.90,  80, 400, N'正常'),
('YP003', N'盐酸二甲双胍片',         3, N'0.5g*20片/盒',    N'盒', N'中美上海施贵宝制药有限公司',       5.20,  8.50,  80, 400, N'正常'),
('YP004', N'奥美拉唑肠溶胶囊',       4, N'20mg*14粒/盒',    N'盒', N'阿斯利康制药有限公司',             9.00, 14.50,  50, 300, N'正常'),
('YP005', N'阿司匹林肠溶片',         2, N'100mg*30片/盒',   N'盒', N'拜耳医药保健有限公司',             4.50,  7.20,  80, 400, N'正常'),
('YP006', N'头孢呋辛酯片',           1, N'0.25g*12片/盒',   N'盒', N'葛兰素史克(中国)投资有限公司',    11.00, 16.80,  50, 300, N'正常'),
('YP007', N'蒙脱石散',               4, N'3g*10袋/盒',      N'盒', N'博福-益普生(天津)制药有限公司',     8.00, 12.50,  60, 300, N'正常'),
('YP008', N'碘伏消毒液',             5, N'100ml/瓶',        N'瓶', N'杭州朗索医用消毒剂有限公司',       4.00,  6.50,  30, 200, N'正常'),
('YP009', N'卡托普利片',             3, N'25mg*100片/瓶',   N'瓶', N'常州制药厂有限公司',               3.20,  5.80,  60, 300, N'正常'),
('YP010', N'维生素C片',              6, N'100mg*100片/瓶',  N'瓶', N'东北制药集团股份有限公司',         2.00,  3.50, 100, 600, N'正常');
GO

-- 2.5 入库单
INSERT INTO dbo.Inbound (InboundNo, SupplierID, InboundDate, UserID, Remark) VALUES
('RK2026112601', 1, '2026-11-26 09:30:00', 2, N'首批常备药品入库'),
('RK2026120101', 2, '2026-12-01 10:15:00', 2, N'心血管及消化类药品补货'),
('RK2026120301', 3, '2026-12-03 14:20:00', 2, N'外用消毒及维生素类药品入库');
GO

-- 2.6 入库明细
INSERT INTO dbo.InboundDetail
    (InboundID, DrugID, BatchNo, Quantity, PurchasePrice, ProductionDate, ExpiryDate)
SELECT i.InboundID, 1, N'20261101', 200, 8.50, '2026-11-01', '2028-10-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026112601'
UNION ALL
SELECT i.InboundID, 2, N'20260915', 150, 6.00, '2026-09-15', '2028-09-14'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026112601'
UNION ALL
SELECT i.InboundID, 4, N'20260201', 60, 9.00, '2026-02-01', '2027-01-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026112601'
UNION ALL
SELECT i.InboundID, 5, N'20260801', 100, 4.50, '2026-08-01', '2028-07-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026112601'
UNION ALL
SELECT i.InboundID, 3, N'20261020', 120, 5.20, '2026-10-20', '2028-10-19'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120101'
UNION ALL
SELECT i.InboundID, 6, N'20260901', 80, 11.00, '2026-09-01', '2028-08-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120101'
UNION ALL
SELECT i.InboundID, 7, N'20261001', 90, 8.00, '2026-10-01', '2028-09-30'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120101'
UNION ALL
SELECT i.InboundID, 8, N'20261101', 50, 4.00, '2026-11-01', '2028-10-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120301'
UNION ALL
SELECT i.InboundID, 9, N'20260701', 70, 3.20, '2026-07-01', '2028-06-30'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120301'
UNION ALL
SELECT i.InboundID, 10, N'20260601', 200, 2.00, '2026-06-01', '2028-05-31'
FROM dbo.Inbound i WHERE i.InboundNo = 'RK2026120301';
GO

-- 2.7 根据入库明细生成库存记录

INSERT INTO dbo.Stock
    (DrugID, BatchNo, ProductionDate, ExpiryDate, Quantity, LastUpdate)
SELECT DrugID,
       BatchNo,
       MIN(ProductionDate),
       MIN(ExpiryDate),
       SUM(Quantity),
       GETDATE()
FROM dbo.InboundDetail
GROUP BY DrugID, BatchNo;
GO

-- 2.8 出库单
INSERT INTO dbo.Outbound (OutboundNo, OutboundDate, Receiver, UserID, Purpose) VALUES
('CK2026120201', '2026-12-02 08:40:00', N'门诊药房',   2, N'门诊日常领用'),
('CK2026120501', '2026-12-05 09:10:00', N'住院部药房', 2, N'住院病区领用'),
('CK2026120801', '2026-12-08 15:00:00', N'急诊科',     2, N'急诊备药'),
('CK2026121001', '2026-12-10 10:30:00', N'门诊药房',   2, N'门诊补充领用');
GO

-- 2.9 出库明细
INSERT INTO dbo.OutboundDetail (OutboundID, DrugID, BatchNo, Quantity, OutboundPrice)
SELECT o.OutboundID, 1, N'20261101', 80, 12.80
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120201'
UNION ALL
SELECT o.OutboundID, 2, N'20260915', 90, 9.90
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120201'
UNION ALL
SELECT o.OutboundID, 3, N'20261020', 30, 8.50
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120501'
UNION ALL
SELECT o.OutboundID, 4, N'20260201', 25, 14.50
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120501'
UNION ALL
SELECT o.OutboundID, 5, N'20260801', 40, 7.20
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120501'
UNION ALL
SELECT o.OutboundID, 6, N'20260901', 20, 16.80
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120801'
UNION ALL
SELECT o.OutboundID, 7, N'20261001', 35, 12.50
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026120801'
UNION ALL
SELECT o.OutboundID, 8, N'20261101', 10, 6.50
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026121001'
UNION ALL
SELECT o.OutboundID, 9, N'20260701', 25, 5.80
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026121001'
UNION ALL
SELECT o.OutboundID, 10, N'20260601', 60, 3.50
FROM dbo.Outbound o WHERE o.OutboundNo = 'CK2026121001';
GO

-- 2.10 根据出库明细扣减库存

IF EXISTS
(
    SELECT 1
    FROM
    (
        SELECT DrugID, BatchNo, SUM(Quantity) AS Quantity
        FROM dbo.OutboundDetail
        GROUP BY DrugID, BatchNo
    ) AS o
    LEFT JOIN dbo.Stock s
        ON s.DrugID = o.DrugID AND s.BatchNo = o.BatchNo
    WHERE ISNULL(s.Quantity, 0) < o.Quantity
)
BEGIN
    RAISERROR(N'出库失败：药品库存不足或批号不存在。', 16, 1);
END
ELSE
BEGIN
    UPDATE s
    SET s.Quantity = s.Quantity - o.Quantity,
        s.LastUpdate = GETDATE()
    FROM dbo.Stock s
    INNER JOIN
    (
        SELECT DrugID, BatchNo, SUM(Quantity) AS Quantity
        FROM dbo.OutboundDetail
        GROUP BY DrugID, BatchNo
    ) AS o
        ON s.DrugID = o.DrugID AND s.BatchNo = o.BatchNo;
END
GO

-- 2.11 新增、修改和删除操作示例

INSERT INTO dbo.Category (CategoryName, Description)
VALUES (N'演示分类', N'用于演示新增操作');
SELECT @@ROWCOUNT AS 新增影响行数;

UPDATE dbo.Category
SET Description = N'用于演示修改操作'
WHERE CategoryName = N'演示分类';
SELECT @@ROWCOUNT AS 修改影响行数;

DELETE FROM dbo.Category
WHERE CategoryName = N'演示分类';
SELECT @@ROWCOUNT AS 删除影响行数;
GO
