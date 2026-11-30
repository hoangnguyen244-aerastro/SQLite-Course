-- Sau rollback, ca hai truy van dau phai tra ve 0 dong
SELECT "Код сотрудника", "Фамилия"
FROM "Сотрудники"
WHERE "Фамилия" = 'Серпухов';

SELECT "Код отдела", "Отдел"
FROM "Отделы"
WHERE "Отдел" = 'Менеджмент';

-- Dem lai: du kien van la 9 nhan vien, 6 phong ban
SELECT 'Сотрудники' AS table_name, COUNT(*) AS row_count FROM "Сотрудники"
UNION ALL
SELECT 'Отделы', COUNT(*) FROM "Отделы";

PRAGMA integrity_check;
