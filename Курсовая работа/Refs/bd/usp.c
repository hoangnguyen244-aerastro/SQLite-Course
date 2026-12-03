#include "main.h"

// Структуры данных для виджета
GtkListStore        *buffer2;    // Буфер таблицы
GtkTreeView         *treeview_usp;     // Таблица
GtkTreeIter         iter2;

// Обозначения полей Группа
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};


// Загрузка таблицы из БД в буфер виджета
int LoadUsp()
{

    char* SQL = "SELECT [Код группы], [Шифр группы] FROM Группа";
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
        gtk_list_store_append (buffer2, &iter2);
        gtk_list_store_set (buffer2, &iter2,
                            C_ID_GROUP, sqlite3_column_int(stmt, C_ID_GROUP),
                            C_SHIFR_GR, sqlite3_column_int(stmt, C_SHIFR_GR),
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
int ReloadUsp(int usp)
{
    gtk_list_store_clear(buffer2);
    char* SQL = "SELECT [Код группы], [Шифр группы] FROM Группа";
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
        gtk_list_store_append (buffer2, &iter2);
        gtk_list_store_set (buffer2, &iter2,
                            C_ID_GROUP, sqlite3_column_int(stmt, C_ID_GROUP),
                            C_SHIFR_GR, sqlite3_column_int(stmt, C_SHIFR_GR),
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
int AddUsp ()
{
    // Вставка новой записи в базу
    char* SQL="INSERT INTO Группа DEFAULT VALUES;";
    // Записываем в БД
    if (sqlite3_exec(db, SQL, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return 1;
    }
    // Получение последней вставленной строки
     char* SQL2 = "SELECT [Код группы], [Шифр группы] FROM Группа ORDER BY [Код группы] DESC LIMIT 1";

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL2, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_append (buffer2, &iter2);
    gtk_list_store_set (buffer2, &iter2,
                            C_ID_GROUP, sqlite3_column_int(stmt, C_ID_GROUP),
                            C_SHIFR_GR, sqlite3_column_int(stmt, C_SHIFR_GR),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Удаление записи
void DeleteUsp ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_usp);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода группы
        gtk_tree_model_get (model, &iter,
                            C_ID_GROUP, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Группа WHERE [Код группы]=");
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
G_MODULE_EXPORT void on_button42_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_usp);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода группы
        gtk_tree_model_get (model, &iter,
                            C_ID_GROUP, &id_data,
                            -1);
        ShowUspStroki(id_data);
    }
}


// Кнопка Добавить
G_MODULE_EXPORT void on_button43_clicked (GtkButton *button, gpointer label)
{
    AddUsp ();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button44_clicked (GtkButton *button, gpointer label)
{
    DeleteUsp ();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button45_clicked (GtkButton *button, gpointer label)
{
    gtk_widget_destroy (wUsp);
}

// Вывод таблицы
void ShowUsp(GtkWidget *win)
{

    bUsp = gtk_builder_new ();
    gtk_builder_add_from_file (bUsp, "main.glade", NULL);
    wUsp = GTK_WIDGET(gtk_builder_get_object(bUsp, "wUsp"));
    buffer2 =  GTK_LIST_STORE(gtk_builder_get_object(bUsp, "liststore4"));
    treeview_usp =  GTK_TREE_VIEW(gtk_builder_get_object(bUsp, "treeview5"));

    gtk_window_set_default_size (GTK_WINDOW (wUsp), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wUsp), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bUsp, NULL);

    if(LoadUsp())
    {
        ShowError();
    }
    gtk_widget_show_all(wUsp);
}
