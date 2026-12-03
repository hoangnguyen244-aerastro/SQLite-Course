#include "main.h"

// Структуры данных для виджета
GtkListStore        *liststore_usp_stroki;     // Буфер таблицы
GtkTreeView         *treeview_usp_stroki;      // Таблица
GtkTreeViewColumn   *column;    // Отображаемая колонка
GtkTreeIter         iter;       // Итератор таблицы (текущая строка)
GtkCellRenderer     *renderer;  // Рендер таблицы (текущая ячейка)

GtkSpinButton   *gShifrGr;

int CurUsp ; // Код успеваемости для текущей группы


// Обозначения полей таблицы "Группа"
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};


// Обозначения полей таблицы "Изучение"
enum
{
    C_ID_IZUCH, C_ID_GROUP_IZUCH, C_PREDMET, C_FIO_PREPOD, C_VID_ZAN, C_CHACI_IZUCH, C_SR_BALL_GR
};



// Загрузка полей группы в главную часть формы
int LoadUsp1(int usp)
{

   char* SQL = "SELECT [Код группы], [Шифр группы] FROM Группа WHERE [Код группы] =";

    sprintf(str, "%s%d",SQL, usp);
  /// ShowSQL(); // Тестовый вывод запроса
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK )
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
      ///  ShowSQL();
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса
    rc = sqlite3_step(stmt);

    // Запись в виджеты
 // Запись в виджеты
    gtk_spin_button_set_value(gShifrGr,sqlite3_column_int(stmt, C_SHIFR_GR));

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Загрузка таблицы из БД в буфер виджета
int LoadUspStroki()
{

  char* SQL = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                WHERE [Код группы]=";

      // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurUsp);
  ///ShowSQL(); // Тестовый вывод запроса

       // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Цикл по SQL-запросу и запись в буфер таблицы
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        gtk_list_store_append (liststore_usp_stroki, &iter);
        gtk_list_store_set (liststore_usp_stroki, &iter,
                            C_ID_IZUCH, sqlite3_column_int(stmt, C_ID_IZUCH),
                            C_ID_GROUP_IZUCH, sqlite3_column_int(stmt, C_ID_GROUP_IZUCH),
                            C_PREDMET, sqlite3_column_text(stmt, C_PREDMET),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_VID_ZAN,  sqlite3_column_text(stmt, C_VID_ZAN),
                            C_CHACI_IZUCH, sqlite3_column_int(stmt, C_CHACI_IZUCH),
                            C_SR_BALL_GR,  sqlite3_column_text(stmt, C_SR_BALL_GR),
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

// Кнопка Открыть
G_MODULE_EXPORT void on_button46_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код плана
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_usp_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_IZUCH, &id_data,
                            -1);
        ShowStrUsp(id_data);
    }
}

// Добавить запись
int AddUspStroki()
{

       // Вставка новой записи в таблицу Изучение
    char* SQL="INSERT INTO Изучение ([Код группы], [Код предмета], [Код преподавателя]) VALUES (";

    sprintf(str, "%s%d,%d,%d)", SQL, CurUsp, 9, 27);
 ///  ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return 1;
    }

    // Получение последней вставленной строки

         char* SQL2 = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                ORDER BY [Код изучения] DESC LIMIT 1";

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL2, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_append (liststore_usp_stroki, &iter);
    gtk_list_store_set (liststore_usp_stroki, &iter,
                            C_ID_IZUCH, sqlite3_column_int(stmt, C_ID_IZUCH),
                            C_ID_GROUP_IZUCH, sqlite3_column_int(stmt, C_ID_GROUP_IZUCH),
                            C_PREDMET, sqlite3_column_text(stmt, C_PREDMET),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_VID_ZAN,  sqlite3_column_text(stmt, C_VID_ZAN),
                            C_CHACI_IZUCH, sqlite3_column_int(stmt, C_CHACI_IZUCH),
                            C_SR_BALL_GR,  sqlite3_column_text(stmt, C_SR_BALL_GR),
                        -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Обновить запись
int ReloadUsp1(int CurStrUsp)
{
    GtkTreeIter iter;
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp_stroki);

    gtk_tree_selection_get_selected (selection, NULL, &iter);


    char* SQL = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                WHERE [Код изучения]=";

     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurStrUsp);
///   ShowSQL(); // Тестовый вывод запроса

       // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_set (liststore_usp_stroki, &iter,
                            C_ID_IZUCH, sqlite3_column_int(stmt, C_ID_IZUCH),
                            C_ID_GROUP_IZUCH, sqlite3_column_int(stmt, C_ID_GROUP_IZUCH),
                            C_PREDMET, sqlite3_column_text(stmt, C_PREDMET),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_VID_ZAN,  sqlite3_column_text(stmt, C_VID_ZAN),
                            C_CHACI_IZUCH, sqlite3_column_int(stmt, C_CHACI_IZUCH),
                            C_SR_BALL_GR,  sqlite3_column_text(stmt, C_SR_BALL_GR),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Удаление записи
void DeleteUspStroki ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_usp_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_IZUCH, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Изучение WHERE [Код изучения]=");
        lenstr+=sprintf(str+lenstr, "%d", id_data);
        lenstr+=sprintf(str+lenstr, ";");
///       ShowSQL(); // Тестовый вывод запроса

        // Записываем в БД
        if (sqlite3_exec(db, str, 0, 0, &err))
        {
            sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
            sqlite3_free(err);
            sqlite3_finalize(stmt);
            return;
        }
    }
    sqlite3_finalize(stmt);
}

// Сохранение записи
void SaveUsp()
{

    int shifr_data=gtk_spin_button_get_value_as_int (gShifrGr);

     // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Группа SET [Шифр группы]=%d, ", shifr_data);
    lenstr+=sprintf(str+lenstr, " WHERE [Код группы]=%d", CurUsp);

///    ShowSQL(); // Тестовый вывод запроса

    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        sqlite3_finalize(stmt);
        return;
    }
    sqlite3_finalize(stmt);
}

// Кнопка Добавить
G_MODULE_EXPORT void on_button47_clicked (GtkButton *button, gpointer label)
{
    AddUspStroki();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button48_clicked (GtkButton *button, gpointer label)
{
    DeleteUspStroki ();
}

// Кнопка Закрыть
G_MODULE_EXPORT void on_button49_clicked (GtkButton *button, gpointer label)
{
    SaveUsp(); // Запись значений в БД
    ReloadUsp(CurUsp); // Обновление записи в окне Изучение предметов в группе
    gtk_widget_destroy (wUspStroki);
}


// Вывод таблицы
void ShowUspStroki(int usp)
{
    CurUsp = usp;

    bUspStroki = gtk_builder_new ();
    gtk_builder_add_from_file (bUspStroki, "main.glade", NULL);
    wUspStroki = GTK_WIDGET(gtk_builder_get_object(bUspStroki, "wUspStroki"));
    liststore_usp_stroki =  GTK_LIST_STORE(gtk_builder_get_object(bUspStroki, "liststore_usp_stroki"));
    treeview_usp_stroki =  GTK_TREE_VIEW(gtk_builder_get_object(bUspStroki, "treeview_usp_stroki"));

    gShifrGr = GTK_SPIN_BUTTON(gtk_builder_get_object(bUspStroki, "gShifrGr"));

    gtk_window_set_default_size (GTK_WINDOW (wUspStroki), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wUspStroki), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bUspStroki, NULL);

    LoadUsp1(usp);
    if(LoadUspStroki())
    {
        ShowError();
    }
    gtk_widget_show_all(wUspStroki);
}
