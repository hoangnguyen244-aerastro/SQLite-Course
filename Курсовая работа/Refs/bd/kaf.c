#include "main.h"

// Структуры данных для виджета
GtkListStore        *buffer3;    // Буфер таблицы
GtkTreeView         *treeview_kaf;     // Таблица
GtkTreeIter         iter3;

// Обозначения полей Кафедра
enum
{
    C_ID_KAF, C_SHIFR_KAF, C_KAF, C_TEL, C_ZAV, C_ZAV_FOTO
};


// Загрузка таблицы из БД в буфер виджета
int LoadKaf()
{

    char* SQL = "SELECT [Код кафедры], [Шифр кафедры], [Наименование кафедры], Телефон, Заведующий, [Фото заведующего] \
                    FROM Кафедра WHERE [Шифр кафедры] != 0 ORDER BY [Наименование кафедры]";

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }


    // Цикл по SQL-запросу и запись в буфер таблицы
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        gtk_list_store_append (buffer3, &iter3);
        gtk_list_store_set (buffer3, &iter3,
                            C_ID_KAF, sqlite3_column_int(stmt, C_ID_KAF),
                            C_SHIFR_KAF, sqlite3_column_int(stmt, C_SHIFR_KAF),
                            C_KAF, sqlite3_column_text(stmt, C_KAF),
                            C_TEL, sqlite3_column_text(stmt, C_TEL),
                            C_ZAV, sqlite3_column_text(stmt, C_ZAV),
                            C_ZAV_FOTO, sqlite3_column_text(stmt, C_ZAV_FOTO),
                            -1);
    }


    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 4;
    }

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Обновить запись
int ReloadKaf(int kaf)
{
    gtk_list_store_clear(buffer3);

        char* SQL = "SELECT [Код кафедры], [Шифр кафедры], [Наименование кафедры], Телефон, Заведующий, [Фото заведующего] \
                    FROM Кафедра WHERE [Шифр кафедры] != 0 ORDER BY [Наименование кафедры]";


    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Цикл по SQL-запросу и запись в буфер таблицы
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        gtk_list_store_append (buffer3, &iter3);
        gtk_list_store_set (buffer3, &iter3,
                            C_ID_KAF, sqlite3_column_int(stmt, C_ID_KAF),
                            C_SHIFR_KAF, sqlite3_column_int(stmt, C_SHIFR_KAF),
                            C_KAF, sqlite3_column_text(stmt, C_KAF),
                            C_TEL, sqlite3_column_text(stmt, C_TEL),
                            C_ZAV, sqlite3_column_text(stmt, C_ZAV),
                            C_ZAV_FOTO, sqlite3_column_text(stmt, C_ZAV_FOTO),
                            -1);
    }
    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 4;
    }

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}


// Добавить запись
int AddKaf ()
{
    // Вставка новой записи в базу
    char* SQL="INSERT INTO Кафедра DEFAULT VALUES;";
    // Записываем в БД
    if (sqlite3_exec(db, SQL, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return 1;
    }
    // Получение последней вставленной строки
     char* SQL2 = "SELECT [Код кафедры], [Шифр кафедры], [Наименование кафедры], Телефон, Заведующий, [Фото заведующего] FROM Кафедра ORDER BY [Код кафедры] DESC LIMIT 1";

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL2, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_append (buffer3, &iter3);
    gtk_list_store_set (buffer3, &iter3,
                            C_ID_KAF, sqlite3_column_int(stmt, C_ID_KAF),
                            C_SHIFR_KAF, sqlite3_column_int(stmt, C_SHIFR_KAF),
                            C_KAF, sqlite3_column_text(stmt, C_KAF),
                            C_TEL, sqlite3_column_text(stmt, C_TEL),
                            C_ZAV, sqlite3_column_text(stmt, C_ZAV),
                            C_ZAV_FOTO, sqlite3_column_text(stmt, C_ZAV_FOTO),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Удаление записи
void DeleteKaf ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_kaf);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_kaf);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода группы
        gtk_tree_model_get (model, &iter,
                            C_ID_KAF, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Кафедра WHERE [Код кафедры]=");
        lenstr+=sprintf(str+lenstr, "%d", id_data);
        lenstr+=sprintf(str+lenstr, ";");
       ///ShowSQL(); // Тестовый вывод запроса
        // Записываем в БД
        if (sqlite3_exec(db, str, 0, 0, &err))
        {
            sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
            sqlite3_free(err);
            return;
        }
    }
}

// Кнопка Открыть
G_MODULE_EXPORT void on_button13_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_kaf);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_kaf);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода группы
        gtk_tree_model_get (model, &iter,
                            C_ID_KAF, &id_data,
                            -1);
       ShowKafStroki(id_data);
    }
}


// Кнопка Добавить
G_MODULE_EXPORT void on_button17_clicked (GtkButton *button, gpointer label)
{
    AddKaf ();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button18_clicked (GtkButton *button, gpointer label)
{
    DeleteKaf ();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button19_clicked (GtkButton *button, gpointer label)
{
    gtk_widget_destroy (wKaf);
}

// Вывод таблицы
void ShowKaf(GtkWidget *win)
{

    builder_kaf = gtk_builder_new ();
    gtk_builder_add_from_file (builder_kaf, "main.glade", NULL);
    wKaf = GTK_WIDGET(gtk_builder_get_object(builder_kaf, "w_kaf"));
    buffer3 =  GTK_LIST_STORE(gtk_builder_get_object(builder_kaf, "liststore3"));
    treeview_kaf =  GTK_TREE_VIEW(gtk_builder_get_object(builder_kaf, "treeview3"));

    gtk_window_set_default_size (GTK_WINDOW (wKaf), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wKaf), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (builder_kaf, NULL);

    if(LoadKaf())
    {
        ShowError();
    }
    gtk_widget_show_all(wKaf);
}
