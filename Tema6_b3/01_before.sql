-- Tema6_b3: Chay tren b14_b3.db - ban SAO, khong phai database goc
SELECT 'Сотрудники' AS table_name, COUNT(*) AS row_count FROM "Сотрудники"
UNION ALL
SELECT 'Отделы', COUNT(*) FROM "Отделы";

SELECT "Код сотрудника", "Фамилия" FROM "Сотрудники"
WHERE "Фамилия" IN ('Петраков', 'Серпухов');
SELECT "Код отдела", "Отдел" FROM "Отделы"
WHERE "Отдел" IN ('IT-отдел', 'Менеджмент');
