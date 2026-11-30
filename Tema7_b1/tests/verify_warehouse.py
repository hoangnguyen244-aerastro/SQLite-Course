#!/usr/bin/env python3
"""Smoke-test the Tema 7 warehouse database without modifying the source DB.

Uses SQLite's in-memory backup and rolls back all simulations. Runs on Python 3.8+.
"""
from pathlib import Path
import argparse
import sqlite3

def test(path: Path):
    if not path.is_file():
        raise FileNotFoundError(f"Missing SQLite database: {path}")
    source = sqlite3.connect(path.resolve().as_uri() + "?mode=ro", uri=True)
    db = sqlite3.connect(":memory:")
    try:
        source.backup(db)
        assert db.execute("PRAGMA integrity_check").fetchone()[0] == "ok"
        tables = {name: typ for name, typ in db.execute(
            "SELECT name,type FROM sqlite_master")}
        for name in ("Товары", "Накладные", "Строки накладной"):
            assert tables.get(name) == "table", f"Missing table: {name}"
        for name in ("Приходные накладные", "Расходные накладные"):
            assert tables.get(name) == "view", f"Missing view: {name}"
        schema = db.execute("SELECT sql FROM sqlite_master WHERE name='Расходные накладные'").fetchone()[0]
        assert "Тип=0" in schema.replace(" ", ""), "Outgoing view must use invoice type 0"

        # Do not depend on any particular original quantity: create independent test product in RAM.
        db.execute("INSERT INTO Товары(Товар,Артикул,Количество,[Цена розничная]) "
                   "VALUES('ТЕСТ ТЕМА7','T7-TEST',10,15)")
        product_id = db.execute("SELECT last_insert_rowid()").fetchone()[0]
        db.execute("INSERT INTO Накладные(Тип,Дата,Номер,Сумма) "
                   "VALUES(0,'2026-11-30',991001,0)")
        doc_id = db.execute("SELECT last_insert_rowid()").fetchone()[0]
        assert db.execute('SELECT COUNT(*) FROM "Расходные накладные" WHERE "Код накладной"=?',
                          (doc_id,)).fetchone()[0] == 1

        # Issue 3 items atomically: stock 10 -> 7.
        with db:
            cur = db.execute("UPDATE Товары SET Количество=Количество-3 "
                             'WHERE "Код товара"=? AND Количество>=3', (product_id,))
            assert cur.rowcount == 1
            db.execute('INSERT INTO "Строки накладной" '
                       '("Код товара","Код накладной",Приход,Расход) VALUES(?,?,0,3)',
                       (product_id,doc_id))
            db.execute("UPDATE Накладные SET Сумма=45 WHERE [Код накладной]=?", (doc_id,))
        assert db.execute('SELECT Количество FROM Товары WHERE "Код товара"=?',
                          (product_id,)).fetchone()[0] == 7
        assert db.execute('SELECT Сумма FROM Накладные WHERE "Код накладной"=?',
                          (doc_id,)).fetchone()[0] == 45

        # Reject over-issue without inventory changes.
        with db:
            cur = db.execute('UPDATE Товары SET Количество=Количество-999 '
                             'WHERE "Код товара"=? AND COALESCE(Количество,0)>=999',
                             (product_id,))
            assert cur.rowcount == 0
        assert db.execute('SELECT Количество FROM Товары WHERE "Код товара"=?',
                          (product_id,)).fetchone()[0] == 7

        # Reverse issue: restore stock to 10; final source DB remains unchanged.
        with db:
            db.execute('DELETE FROM "Строки накладной" WHERE "Код накладной"=?', (doc_id,))
            db.execute('UPDATE Товары SET Количество=Количество+3 '
                       'WHERE "Код товара"=?', (product_id,))
            db.execute('DELETE FROM Накладные WHERE "Код накладной"=?', (doc_id,))
        assert db.execute('SELECT Количество FROM Товары WHERE "Код товара"=?',
                          (product_id,)).fetchone()[0] == 10
        assert db.execute("PRAGMA integrity_check").fetchone()[0] == "ok"
        print("PASS: schema, integrity, outgoing invoice view")
        print("PASS: isolated inventory 10->7, total 45, reject over-issue, restore to 10")
        print("PASS: original b16.db not modified (all operations were in-memory)")
    finally:
        db.close()
        source.close()

if __name__ == "__main__":
    p=argparse.ArgumentParser()
    p.add_argument("database", nargs="?", default="Tema7_b1/b16/bin/Debug/b16.db")
    args=p.parse_args()
    test(Path(args.database))
