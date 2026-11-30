SELECT "Код сотрудника", "Фамилия"
FROM "Сотрудники"
WHERE "Фамилия" = 'Петраков';

SELECT "Код отдела", "Отдел"
FROM "Отделы"
WHERE "Отдел" = 'IT-отдел';

SELECT 'Сотрудники' AS table_name, COUNT(*) AS row_count FROM "Сотрудники"
UNION ALL
SELECT 'Отделы', COUNT(*) FROM "Отделы";
