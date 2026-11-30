# Tema 7 — b16: crash fix candidate and Windows verification

## Current status (2026-11-30)
- Project builds on student's Windows Code::Blocks 17.12 with 0 errors and 5 warnings (before this patch).
- Student tested main window, products, incoming invoices, settings, and saving the extra product fields.
- Opening an outgoing invoice crashes Windows with `0xC0000005` (access violation).
- A new empty outgoing invoice with ID **63** was written to `Накладные` before the crash. Do **not** click Add again merely to reproduce it.
- This branch is a **candidate fix**, not a verified Windows resolution.

## Source changes
- `b16/rash_editor.c`: store quantity and retail price as formatted strings in the GTK list model (which is displayed with `GtkCellRendererText`). This avoids potentially unsafe runtime conversions in the older GTK build; other crash causes remain possible.
- Write local stage markers to `bin/Debug/tema7_rash_debug.log` as the outgoing editor opens. This log is ignored by Git.
- Remove tracked compiler outputs and the redundant second backup; retain the working database and `b16_backup.db`.

## Run on Windows
1. In GitHub Desktop, switch to this branch and Pull. **Back up your existing local `b16.db` before replacing any files.**
2. Copy the entire patched `Tema7_b1/b16` project into `C:\\Work\\Tema7_b1\\b16` (or open the project directly from the GitHub checkout), preserving your working database. Avoid mixing old and new `.c` files.
3. Open `b16.cbp` with Code::Blocks; select Debug; use `Сборка → Пересобрать` and ensure 0 errors.
4. Start F9; choose `Расходные накладные`; select the existing invoice **0** dated 2026-11-30 (database ID 63); click `Открыть` once.
5. If it crashes, stop and send `bin/Debug/tema7_rash_debug.log` plus Code::Blocks Build/Debugger log. Last written stage helps locate the failure.
6. If the editor opens, fill `Номер=1001`, `Дата=2026-11-30`, supplier `Альфа`, buyer `Тестовый клиент`. Save the header, choose `Лампа`, quantity 1, and add a line *once*.
7. Exit the app and inspect the DB in SQLiteStudio. Check inventory and outgoing line before claiming the task complete.

## Read-only verification SQL
```sql
SELECT "Код товара",Товар,Количество,"Цена розничная"
FROM Товары WHERE Товар='Лампа';

SELECT "Код накладной",Тип,Номер,Дата,Поставщик,Покупатель,Сумма
FROM Накладные WHERE "Код накладной"=63;

SELECT "Код накладной","Код товара",Расход
FROM "Строки накладной" WHERE "Код накладной"=63;
```
Expected after a successful one-item issue, if the pre-issue quantity was 4: remaining quantity 3, total 180; if not, **do not falsify results**.

## Cleanup policy
Only generated `.o`, `.exe`, `.depend`, `.layout` and a redundant second DB backup were removed from tracking. The original `b16.db`, one `b16_backup.db`, source `.c/.h`, `main.glade`, and `b16.cbp` are preserved. Other historical folders (`Tema7_b1_configured`, `Tema7_preflight`) were deliberately not deleted: their role as references is not verified as redundant.

## Remaining acceptance criteria
- Rebuild on Windows succeeds, editor opens without access violation.
- One outgoing line decreases stock by exactly 1; refusing over-issue leaves stock unchanged.
- Deleting a line restores stock, if tested.
- Actual screenshots and final Russian report should be produced only after verification.
