#include "main.h"

// Структуры данных для виджета
GtkListStore        *buffer2;    // Буфер таблицы
GtkTreeView         *treeview_group;     // Таблица
GtkTreeIter         iter2;


// Обозначения полей Группа
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};



// Загрузка таблицы из БД в буфер виджета
int LoadGroup()
{

    char* SQL = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа";
    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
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
                            C_KOL_ST, sqlite3_column_int(stmt, C_KOL_ST),
                            C_PROH_BALL, sqlite3_column_text(stmt, C_PROH_BALL),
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
int ReloadGroup(int group)
{
    gtk_list_store_clear(buffer2);
    char* SQL = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа";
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
                            C_KOL_ST, sqlite3_column_int(stmt, C_KOL_ST),
                            C_PROH_BALL, sqlite3_column_text(stmt, C_PROH_BALL),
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
int AddGroup ()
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
     char* SQL2 = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа ORDER BY [Код группы] DESC LIMIT 1";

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
                            C_KOL_ST, sqlite3_column_int(stmt, C_KOL_ST),
                            C_PROH_BALL, sqlite3_column_text(stmt, C_PROH_BALL),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Удаление записи
void DeleteGroup ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_group);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_group);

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
G_MODULE_EXPORT void on_button8_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_group);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_group);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода группы
        gtk_tree_model_get (model, &iter,
                            C_ID_GROUP, &id_data,
                            -1);
        ShowGroupStroki(id_data);
    }
}


// Кнопка Добавить
G_MODULE_EXPORT void on_button9_clicked (GtkButton *button, gpointer label)
{
    AddGroup ();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button10_clicked (GtkButton *button, gpointer label)
{
    DeleteGroup ();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button11_clicked (GtkButton *button, gpointer label)
{
    gtk_widget_destroy (wGroup);
}

// Вывод таблицы
void ShowGroup(GtkWidget *win)
{

    builder_group = gtk_builder_new ();
    gtk_builder_add_from_file (builder_group, "main.glade", NULL);
    wGroup = GTK_WIDGET(gtk_builder_get_object(builder_group, "w_group"));
    buffer2 =  GTK_LIST_STORE(gtk_builder_get_object(builder_group, "liststore2"));
    treeview_group =  GTK_TREE_VIEW(gtk_builder_get_object(builder_group, "treeview2"));

    gtk_window_set_default_size (GTK_WINDOW (wGroup), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wGroup), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (builder_group, NULL);

    if(LoadGroup())
    {
        ShowError();
    }
    gtk_widget_show_all(wGroup);
}
