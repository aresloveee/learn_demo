-- ----------------------------------------------------------------------------
-- 1.1 创建数据库
--     
-- ----------------------------------------------------------------------------

USE master;
GO

IF DB_ID(N'MedicineInventoryDB') IS NOT NULL
BEGIN
    ALTER DATABASE MedicineInventoryDB SET SINGLE_USER WITH ROLLBACK IMMEDIATE;
    DROP DATABASE MedicineInventoryDB;
END
GO

CREATE DATABASE MedicineInventoryDB;
GO

USE MedicineInventoryDB;
GO

SET QUOTED_IDENTIFIER ON;
GO

SET DATEFORMAT ymd;
GO





-- ----------------------------------------------------------------------------
-- 1.2 创建数据表
-- ----------------------------------------------------------------------------

-- 1. 药品分类表
CREATE TABLE dbo.Category
(
    CategoryID      INT             IDENTITY(1,1) NOT NULL,
    CategoryName    NVARCHAR(20)    NOT NULL,
    Description     NVARCHAR(100)   NULL,
    CONSTRAINT PK_Category PRIMARY KEY CLUSTERED (CategoryID),
    CONSTRAINT UQ_Category_Name UNIQUE (CategoryName)
);
GO

-- 2. 供应商表
CREATE TABLE dbo.Supplier
(
    SupplierID      INT             IDENTITY(1,1) NOT NULL,
    SupplierName    NVARCHAR(50)    NOT NULL,
    ContactPerson   NVARCHAR(20)    NULL,
    Phone           VARCHAR(20)     NULL,
    Address         NVARCHAR(100)   NULL,
    CONSTRAINT PK_Supplier PRIMARY KEY CLUSTERED (SupplierID),
    CONSTRAINT UQ_Supplier_Name UNIQUE (SupplierName)
);
GO

-- 3. 药品表
CREATE TABLE dbo.Drug
(
    DrugID          INT             IDENTITY(1,1) NOT NULL,
    DrugCode        VARCHAR(20)     NOT NULL,
    DrugName        NVARCHAR(50)    NOT NULL,
    CategoryID      INT             NOT NULL,
    Specification   NVARCHAR(50)    NOT NULL,
    Unit            NVARCHAR(10)    NOT NULL,
    Manufacturer    NVARCHAR(50)    NULL,
    PurchasePrice   DECIMAL(10,2)   NOT NULL,
    RetailPrice     DECIMAL(10,2)   NOT NULL,
    MinStock        INT             NOT NULL CONSTRAINT DF_Drug_MinStock DEFAULT (10),
    MaxStock        INT             NOT NULL CONSTRAINT DF_Drug_MaxStock DEFAULT (1000),
    Status          NVARCHAR(10)    NOT NULL CONSTRAINT DF_Drug_Status DEFAULT (N'正常'),
    CONSTRAINT PK_Drug PRIMARY KEY CLUSTERED (DrugID),
    CONSTRAINT UQ_Drug_Code UNIQUE (DrugCode),
    CONSTRAINT FK_Drug_Category FOREIGN KEY (CategoryID)
        REFERENCES dbo.Category (CategoryID),
    CONSTRAINT CK_Drug_Price CHECK (PurchasePrice >= 0 AND RetailPrice >= 0),
    CONSTRAINT CK_Drug_StockRange CHECK (MinStock >= 0 AND MaxStock >= MinStock),
    CONSTRAINT CK_Drug_Status CHECK (Status IN (N'正常', N'停用'))
);
GO

-- 4. 系统用户表
CREATE TABLE dbo.SysUser
(
    UserID          INT             IDENTITY(1,1) NOT NULL,
    UserName        NVARCHAR(20)    NOT NULL,
    LoginPassword   NVARCHAR(50)    NOT NULL,
    RealName        NVARCHAR(20)    NOT NULL,
    UserRole        NVARCHAR(10)    NOT NULL,
    Phone           VARCHAR(20)     NULL,
    CreateTime      DATETIME        NOT NULL CONSTRAINT DF_SysUser_CreateTime DEFAULT (GETDATE()),
    CONSTRAINT PK_SysUser PRIMARY KEY CLUSTERED (UserID),
    CONSTRAINT UQ_SysUser_UserName UNIQUE (UserName),
    CONSTRAINT CK_SysUser_Role CHECK (UserRole IN (N'系统管理员', N'仓库管理员', N'采购员'))
);
GO

-- 5. 入库单表
CREATE TABLE dbo.Inbound
(
    InboundID       INT             IDENTITY(1,1) NOT NULL,
    InboundNo       VARCHAR(20)     NOT NULL,
    SupplierID      INT             NOT NULL,
    InboundDate     DATETIME        NOT NULL CONSTRAINT DF_Inbound_Date DEFAULT (GETDATE()),
    UserID          INT             NOT NULL,
    Remark          NVARCHAR(100)   NULL,
    CONSTRAINT PK_Inbound PRIMARY KEY CLUSTERED (InboundID),
    CONSTRAINT UQ_Inbound_No UNIQUE (InboundNo),
    CONSTRAINT FK_Inbound_Supplier FOREIGN KEY (SupplierID)
        REFERENCES dbo.Supplier (SupplierID),
    CONSTRAINT FK_Inbound_User FOREIGN KEY (UserID)
        REFERENCES dbo.SysUser (UserID)
);
GO

-- 6. 入库明细表
CREATE TABLE dbo.InboundDetail
(
    InboundDetailID INT             IDENTITY(1,1) NOT NULL,
    InboundID       INT             NOT NULL,
    DrugID          INT             NOT NULL,
    BatchNo         NVARCHAR(30)    NOT NULL,
    Quantity        INT             NOT NULL,
    PurchasePrice   DECIMAL(10,2)   NOT NULL,
    ProductionDate  DATE            NULL,
    ExpiryDate      DATE            NULL,
    Amount          AS (CONVERT(DECIMAL(12,2), Quantity * PurchasePrice)) PERSISTED,
    CONSTRAINT PK_InboundDetail PRIMARY KEY CLUSTERED (InboundDetailID),
    CONSTRAINT FK_InboundDetail_Inbound FOREIGN KEY (InboundID)
        REFERENCES dbo.Inbound (InboundID),
    CONSTRAINT FK_InboundDetail_Drug FOREIGN KEY (DrugID)
        REFERENCES dbo.Drug (DrugID),
    CONSTRAINT CK_InboundDetail_Quantity CHECK (Quantity > 0),
    CONSTRAINT CK_InboundDetail_Price CHECK (PurchasePrice >= 0),
    CONSTRAINT CK_InboundDetail_Date CHECK
        (ProductionDate IS NULL OR ExpiryDate IS NULL OR ExpiryDate >= ProductionDate)
);
GO

-- 7. 出库单表
CREATE TABLE dbo.Outbound
(
    OutboundID      INT             IDENTITY(1,1) NOT NULL,
    OutboundNo      VARCHAR(20)     NOT NULL,
    OutboundDate    DATETIME        NOT NULL CONSTRAINT DF_Outbound_Date DEFAULT (GETDATE()),
    Receiver        NVARCHAR(50)    NOT NULL,
    UserID          INT             NOT NULL,
    Purpose         NVARCHAR(100)   NULL,
    CONSTRAINT PK_Outbound PRIMARY KEY CLUSTERED (OutboundID),
    CONSTRAINT UQ_Outbound_No UNIQUE (OutboundNo),
    CONSTRAINT FK_Outbound_User FOREIGN KEY (UserID)
        REFERENCES dbo.SysUser (UserID)
);
GO

-- 8. 出库明细表
CREATE TABLE dbo.OutboundDetail
(
    OutboundDetailID INT            IDENTITY(1,1) NOT NULL,
    OutboundID      INT             NOT NULL,
    DrugID          INT             NOT NULL,
    BatchNo         NVARCHAR(30)    NOT NULL,
    Quantity        INT             NOT NULL,
    OutboundPrice   DECIMAL(10,2)   NOT NULL,
    Amount          AS (CONVERT(DECIMAL(12,2), Quantity * OutboundPrice)) PERSISTED,
    CONSTRAINT PK_OutboundDetail PRIMARY KEY CLUSTERED (OutboundDetailID),
    CONSTRAINT FK_OutboundDetail_Outbound FOREIGN KEY (OutboundID)
        REFERENCES dbo.Outbound (OutboundID),
    CONSTRAINT FK_OutboundDetail_Drug FOREIGN KEY (DrugID)
        REFERENCES dbo.Drug (DrugID),
    CONSTRAINT CK_OutboundDetail_Quantity CHECK (Quantity > 0),
    CONSTRAINT CK_OutboundDetail_Price CHECK (OutboundPrice >= 0)
);
GO

-- 9. 库存表（按药品、批号保存当前库存）
CREATE TABLE dbo.Stock
(
    StockID         INT             IDENTITY(1,1) NOT NULL,
    DrugID          INT             NOT NULL,
    BatchNo         NVARCHAR(30)    NOT NULL,
    ProductionDate  DATE            NULL,
    ExpiryDate      DATE            NULL,
    Quantity        INT             NOT NULL CONSTRAINT DF_Stock_Quantity DEFAULT (0),
    LastUpdate      DATETIME        NOT NULL CONSTRAINT DF_Stock_LastUpdate DEFAULT (GETDATE()),
    CONSTRAINT PK_Stock PRIMARY KEY CLUSTERED (StockID),
    CONSTRAINT UQ_Stock_DrugBatch UNIQUE (DrugID, BatchNo),
    CONSTRAINT FK_Stock_Drug FOREIGN KEY (DrugID)
        REFERENCES dbo.Drug (DrugID),
    CONSTRAINT CK_Stock_Quantity CHECK (Quantity >= 0)
);
GO

-- ----------------------------------------------------------------------------
-- 1.3 创建视图
-- ----------------------------------------------------------------------------

-- 1.3.1 药品库存总览视图
CREATE VIEW dbo.vw_DrugStock
AS
SELECT d.DrugID,
       d.DrugCode,
       d.DrugName,
       c.CategoryName,
       d.Specification,
       d.Unit,
       d.Manufacturer,
       d.PurchasePrice,
       d.RetailPrice,
       d.MinStock,
       d.MaxStock,
       ISNULL(q.StockQuantity, 0) AS StockQuantity,
       CONVERT(DECIMAL(14,2), ISNULL(q.StockQuantity, 0) * d.PurchasePrice) AS StockValue,
       CASE
           WHEN ISNULL(q.StockQuantity, 0) = 0 THEN N'缺货'
           WHEN ISNULL(q.StockQuantity, 0) < d.MinStock THEN N'库存不足'
           WHEN ISNULL(q.StockQuantity, 0) > d.MaxStock THEN N'库存超限'
           ELSE N'正常'
       END AS StockStatus
FROM dbo.Drug d
INNER JOIN dbo.Category c ON d.CategoryID = c.CategoryID
LEFT JOIN
(
    SELECT DrugID, SUM(Quantity) AS StockQuantity
    FROM dbo.Stock
    GROUP BY DrugID
) q ON d.DrugID = q.DrugID;
GO

-- 1.3.2 入库明细视图
CREATE VIEW dbo.vw_InboundDetail
AS
SELECT i.InboundID,
       i.InboundNo,
       i.InboundDate,
       s.SupplierName,
       d.DrugCode,
       d.DrugName,
       d.Specification,
       d.Unit,
       di.BatchNo,
       di.Quantity,
       di.PurchasePrice,
       di.Amount,
       di.ProductionDate,
       di.ExpiryDate,
       u.RealName AS OperatorName
FROM dbo.Inbound i
INNER JOIN dbo.Supplier s ON i.SupplierID = s.SupplierID
INNER JOIN dbo.InboundDetail di ON i.InboundID = di.InboundID
INNER JOIN dbo.Drug d ON di.DrugID = d.DrugID
INNER JOIN dbo.SysUser u ON i.UserID = u.UserID;
GO

-- 1.3.3 出库明细视图
CREATE VIEW dbo.vw_OutboundDetail
AS
SELECT o.OutboundID,
       o.OutboundNo,
       o.OutboundDate,
       o.Receiver,
       d.DrugCode,
       d.DrugName,
       d.Specification,
       d.Unit,
       od.BatchNo,
       od.Quantity,
       od.OutboundPrice,
       od.Amount,
       u.RealName AS OperatorName,
       o.Purpose
FROM dbo.Outbound o
INNER JOIN dbo.OutboundDetail od ON o.OutboundID = od.OutboundID
INNER JOIN dbo.Drug d ON od.DrugID = d.DrugID
INNER JOIN dbo.SysUser u ON o.UserID = u.UserID;
GO

-- 1.3.4 库存预警视图
CREATE VIEW dbo.vw_StockWarning
AS
SELECT DrugCode,
       DrugName,
       CategoryName,
       Specification,
       Unit,
       StockQuantity,
       MinStock,
       MinStock - StockQuantity AS Shortage,
       StockStatus
FROM dbo.vw_DrugStock
WHERE StockQuantity < MinStock;
GO

-- 1.3.5 近效期库存视图（查询基准日为执行查询时的系统日期）
CREATE VIEW dbo.vw_NearExpiryStock
AS
SELECT d.DrugCode,
       d.DrugName,
       d.Specification,
       d.Unit,
       s.BatchNo,
       s.Quantity,
       s.ProductionDate,
       s.ExpiryDate,
       DATEDIFF(DAY, CAST(GETDATE() AS DATE), s.ExpiryDate) AS DaysLeft
FROM dbo.Stock s
INNER JOIN dbo.Drug d ON s.DrugID = d.DrugID
WHERE s.Quantity > 0
  AND s.ExpiryDate IS NOT NULL
  AND s.ExpiryDate >= CAST(GETDATE() AS DATE)
  AND s.ExpiryDate <= DATEADD(DAY, 90, CAST(GETDATE() AS DATE));
GO
