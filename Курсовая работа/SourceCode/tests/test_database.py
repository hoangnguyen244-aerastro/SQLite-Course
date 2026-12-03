"""Deterministic integration checks of the project schema and seed data."""
import pathlib
import sqlite3
import unittest
ROOT = pathlib.Path(__file__).resolve().parents[1]
class WarehouseTests(unittest.TestCase):
    def setUp(self):
        self.db = sqlite3.connect(':memory:')
        self.db.execute('PRAGMA foreign_keys=ON')
        self.db.executescript((ROOT/'sql/schema.sql').read_text(encoding='utf-8'))
        self.db.executescript((ROOT/'sql/seed.sql').read_text(encoding='utf-8'))
    def tearDown(self): self.db.close()
    def test_foreign_keys(self):
        self.assertEqual(self.db.execute('PRAGMA foreign_key_check').fetchall(), [])
        with self.assertRaises(sqlite3.IntegrityError):
            self.db.execute("INSERT INTO products(category_id,sku,name) VALUES(999,'bad','bad')")
    def test_seed_and_stock(self):
        self.assertEqual(self.db.execute('SELECT count(*) FROM products').fetchone()[0],5)
        self.assertEqual(self.db.execute('SELECT stock FROM v_stock WHERE product_id=1').fetchone()[0],17)
        self.assertEqual(self.db.execute('SELECT stock FROM v_stock WHERE product_id=2').fetchone()[0],35)
    def test_total_and_constraints(self):
        self.assertEqual(self.db.execute('SELECT total_kopecks FROM v_invoice_totals WHERE id=2').fetchone()[0],535000)
        with self.assertRaises(sqlite3.IntegrityError):
            self.db.execute('INSERT INTO invoice_lines(invoice_id,product_id,quantity) VALUES(1,4,-2)')
    def test_transaction_rollback(self):
        count=self.db.execute('SELECT COUNT(*) FROM partners').fetchone()[0]
        self.db.execute('BEGIN')
        self.db.execute("INSERT INTO partners(name) VALUES('Проверка')")
        self.db.rollback()
        self.assertEqual(self.db.execute('SELECT COUNT(*) FROM partners').fetchone()[0],count)
if __name__=='__main__': unittest.main()
