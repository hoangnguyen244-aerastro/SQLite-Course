-- Tema 6 / Задание 3: выполнить ТОЛЬКО на резервной копии b14.db.
-- Проверьте существование полей в SQLiteStudio заранее:
-- PRAGMA table_info("Сотрудники"); PRAGMA table_info("Отделы");
BEGIN TRANSACTION;
INSERT INTO "Сотрудники" ("Фамилия") VALUES ('Петраков');
INSERT INTO "Отделы" ("Отдел") VALUES ('IT-отдел');
COMMIT;

SELECT "Код сотрудника", "Фамилия" FROM "Сотрудники" WHERE "Фамилия"='Петраков';
SELECT "Код отдела", "Отдел" FROM "Отделы" WHERE "Отдел"='IT-отдел';
