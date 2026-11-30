BEGIN TRANSACTION;
INSERT INTO "Сотрудники" ("Фамилия") VALUES ('Серпухов');
INSERT INTO "Отделы" ("Отдел") VALUES ('Менеджмент');
ROLLBACK;
