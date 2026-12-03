PRAGMA foreign_keys = ON;
CREATE TABLE IF NOT EXISTS categories (
 id INTEGER PRIMARY KEY, name TEXT NOT NULL UNIQUE CHECK(length(trim(name)) > 0)
);
CREATE TABLE IF NOT EXISTS partners (
 id INTEGER PRIMARY KEY, name TEXT NOT NULL, contact TEXT NOT NULL DEFAULT '', address TEXT NOT NULL DEFAULT '',
 CHECK(length(trim(name)) > 0)
);
CREATE TABLE IF NOT EXISTS products (
 id INTEGER PRIMARY KEY, category_id INTEGER NOT NULL REFERENCES categories(id) ON DELETE RESTRICT,
 sku TEXT NOT NULL UNIQUE, name TEXT NOT NULL, unit TEXT NOT NULL DEFAULT 'шт.', price_kopecks INTEGER NOT NULL DEFAULT 0 CHECK(price_kopecks >= 0),
 CHECK(length(trim(sku)) > 0 AND length(trim(name)) > 0)
);
CREATE TABLE IF NOT EXISTS invoices (
 id INTEGER PRIMARY KEY, number TEXT NOT NULL UNIQUE, movement TEXT NOT NULL CHECK(movement IN ('IN','OUT')),
 partner_id INTEGER NOT NULL REFERENCES partners(id) ON DELETE RESTRICT,
 invoice_date TEXT NOT NULL CHECK(invoice_date GLOB '????-??-??'), note TEXT NOT NULL DEFAULT ''
);
CREATE TABLE IF NOT EXISTS invoice_lines (
 id INTEGER PRIMARY KEY, invoice_id INTEGER NOT NULL REFERENCES invoices(id) ON DELETE CASCADE,
 product_id INTEGER NOT NULL REFERENCES products(id) ON DELETE RESTRICT,
 quantity INTEGER NOT NULL CHECK(quantity > 0), unit_price_kopecks INTEGER NOT NULL CHECK(unit_price_kopecks >= 0),
 UNIQUE(invoice_id,product_id)
);
CREATE INDEX IF NOT EXISTS idx_products_category ON products(category_id);
CREATE INDEX IF NOT EXISTS idx_invoices_partner_date ON invoices(partner_id,invoice_date);
CREATE INDEX IF NOT EXISTS idx_lines_product ON invoice_lines(product_id);
CREATE VIEW IF NOT EXISTS v_stock AS
SELECT p.id AS product_id,p.sku,p.name,
 COALESCE(SUM(CASE i.movement WHEN 'IN' THEN il.quantity WHEN 'OUT' THEN -il.quantity END),0) AS stock
 FROM products p LEFT JOIN invoice_lines il ON il.product_id=p.id
 LEFT JOIN invoices i ON i.id=il.invoice_id GROUP BY p.id;
CREATE VIEW IF NOT EXISTS v_invoice_totals AS
 SELECT i.id,i.number,i.movement,i.invoice_date,p.name AS partner,
 COALESCE(SUM(l.quantity*l.unit_price_kopecks),0) AS total_kopecks
 FROM invoices i JOIN partners p ON p.id=i.partner_id LEFT JOIN invoice_lines l ON l.invoice_id=i.id GROUP BY i.id;