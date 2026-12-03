PRAGMA foreign_keys=ON;
BEGIN;
INSERT OR IGNORE INTO categories(id,name) VALUES (1,'Электроника'),(2,'Канцелярия'),(3,'Освещение');
INSERT OR IGNORE INTO partners(id,name,contact,address) VALUES
 (1,'ООО Альфа','+7 000 000-01-01','Санкт-Петербург'),
 (2,'ООО Бета','+7 000 000-02-02','Санкт-Петербург'),
 (3,'ООО Гамма','+7 000 000-03-03','Москва');
INSERT OR IGNORE INTO products(id,category_id,sku,name,unit,price_kopecks) VALUES
 (1,1,'EL-001','Клавиатура','шт.',120000),(2,2,'OF-001','Бумага A4','пач.',35000),
 (3,3,'LT-001','Лампа настольная','шт.',189000),(4,1,'EL-002','Мышь','шт.',70000),
 (5,2,'OF-002','Папка','шт.',15000);
INSERT OR IGNORE INTO invoices(id,number,movement,partner_id,invoice_date,note) VALUES
 (1,'П-001','IN',1,'2026-11-20','Поставка'),(2,'Р-001','OUT',2,'2026-11-21','Продажа');
INSERT OR IGNORE INTO invoice_lines(id,invoice_id,product_id,quantity,unit_price_kopecks) VALUES
 (1,1,1,20,120000),(2,1,2,40,35000),(3,1,3,10,189000),
 (4,2,1,3,120000),(5,2,2,5,35000);
COMMIT;