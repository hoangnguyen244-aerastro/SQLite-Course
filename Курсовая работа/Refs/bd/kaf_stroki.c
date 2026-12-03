#include "main.h"

// Структуры данных для виджета
GtkListStore        *liststore_kaf_stroki;     // Буфер таблицы
GtkTreeView         *treeview_kaf_stroki;      // Таблица
GtkTreeViewColumn   *column;    // Отображаемая колонка
GtkTreeIter         iter;       // Итератор таблицы (текущая строка)
GtkCellRenderer     *renderer;  // Рендер таблицы (текущая ячейка)

GtkSpinButton   *gShifrKaf;
GtkWidget       *gKaf;
GtkWidget       *gTelefon;
GtkWidget       *gZav;
GtkWidget       *gFotoZav;

int CurKaf ; // Код текущей кафедры
char CurFoto[256];

// Обозначения полей таблицы "Кафедра"
enum
{
    C_ID_KAF, C_SHIFR_KAF, C_KAF, C_TEL, C_ZAV, C_ZAV_FOTO
};

// Обозначения полей таблицы "Преподаватель"
enum
{
    C_ID_PREPOD, C_TABN, C_FIO_PREPOD, C_STEPEN, C_ZVANIE, C_ID_KAF_PREPOD
};


// Загрузка полей кафедры
int LoadKaf1(int kaf)
{

   char* SQL = "SELECT [Код кафедры], [Шифр кафедры], [Наименование кафедры], Телефон, Заведующий, [Фото заведующего] FROM Кафедра WHERE [Код кафедры] =";

    sprintf(str, "%s%d",SQL, kaf);
    ///ShowSQL(); // Тестовый вывод запроса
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
    gtk_spin_button_set_value(gShifrKaf,sqlite3_column_int(stmt, C_SHIFR_KAF));

        // Вывод наименования кафедры
    if (sqlite3_column_text(stmt, C_KAF)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_KAF));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gKaf),str);

           // Вывод номера телефона
    if (sqlite3_column_text(stmt, C_TEL)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_TEL));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gTelefon),str);

          // Вывод ФИО заведующего
    if (sqlite3_column_text(stmt, C_ZAV)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_ZAV));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gZav),str);


    // Получение имени фото
    if (sqlite3_column_text(stmt, C_ZAV_FOTO) > 0)
    {
        sprintf(CurFoto,"%s", sqlite3_column_text(stmt, C_ZAV_FOTO));
        gtk_image_set_from_file (GTK_IMAGE(gFotoZav), CurFoto);
    }
    else
    {
        strcpy(CurFoto,"");
    }


    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Загрузка таблицы из БД в буфер виджета
int LoadKafStroki()
{

     char* SQL = "SELECT Преподаватель.[Код преподавателя], Преподаватель.[Табельный номер], Преподаватель.ФИО, Преподаватель.Степень, \
                Преподаватель.Звание, Преподаватель.[Код кафедры]FROM Преподаватель JOIN Кафедра ON Кафедра.[Код кафедры] = Преподаватель.[Код кафедры] WHERE Преподаватель.[Код кафедры]=";


     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurKaf);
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
        gtk_list_store_append (liststore_kaf_stroki, &iter);
        gtk_list_store_set (liststore_kaf_stroki, &iter,
                            C_ID_PREPOD, sqlite3_column_int(stmt, C_ID_PREPOD),
                            C_TABN, sqlite3_column_int(stmt, C_TABN),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_STEPEN,  sqlite3_column_text(stmt, C_STEPEN),
                            C_ZVANIE,  sqlite3_column_text(stmt, C_ZVANIE),
                            C_ID_KAF_PREPOD, sqlite3_column_int(stmt, C_ID_KAF_PREPOD),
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
G_MODULE_EXPORT void on_button26_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код кафедры
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_kaf_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_kaf_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_PREPOD, &id_data,
                            -1);
       ShowStrKaf(id_data);
    }
}

// Добавить запись
int AddKafStroki()
{

    // Вставка новой записи в таблицу Преподаватель
    char* SQL="INSERT INTO Преподаватель ([Код кафедры]) VALUES (";

    sprintf(str, "%s%d)", SQL, CurKaf);
 ///   ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return 1;
    }

    // Получение последней вставленной строки

       char* SQL2 = "SELECT Преподаватель.[Код преподавателя], Преподаватель.[Табельный номер], Преподаватель.ФИО, Преподаватель.Степень, \
                Преподаватель.Звание, Преподаватель.[Код кафедры]FROM Преподаватель JOIN Кафедра ON Кафедра.[Код кафедры] = Преподаватель.[Код кафедры] ORDER BY [Код преподавателя] DESC LIMIT 1";


    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL2, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_append (liststore_kaf_stroki, &iter);
    gtk_list_store_set (liststore_kaf_stroki, &iter,
                            C_ID_PREPOD, sqlite3_column_int(stmt, C_ID_PREPOD),
                            C_TABN, sqlite3_column_int(stmt, C_TABN),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_STEPEN,  sqlite3_column_text(stmt, C_STEPEN),
                            C_ZVANIE,  sqlite3_column_text(stmt, C_ZVANIE),
                            C_ID_KAF_PREPOD, sqlite3_column_int(stmt, C_ID_KAF_PREPOD),
                        -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Обновить запись
int ReloadKaf1(int CurStrKaf)
{
    GtkTreeIter iter;
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_kaf_stroki);

    gtk_tree_selection_get_selected (selection, NULL, &iter);

    char* SQL = "SELECT Преподаватель.[Код преподавателя], Преподаватель.[Табельный номер], Преподаватель.ФИО, Преподаватель.Степень, \
                Преподаватель.Звание, Преподаватель.[Код кафедры]FROM Преподаватель JOIN Кафедра ON Кафедра.[Код кафедры] = Преподаватель.[Код кафедры] WHERE Преподаватель.[Код преподавателя]=";



     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurStrKaf);
    ///ShowSQL(); // Тестовый вывод запроса

       // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }


    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_set (liststore_kaf_stroki, &iter,
                            C_ID_PREPOD, sqlite3_column_int(stmt, C_ID_PREPOD),
                            C_TABN, sqlite3_column_int(stmt, C_TABN),
                            C_FIO_PREPOD, sqlite3_column_text(stmt, C_FIO_PREPOD),
                            C_STEPEN,  sqlite3_column_text(stmt, C_STEPEN),
                            C_ZVANIE,  sqlite3_column_text(stmt, C_ZVANIE),
                            C_ID_KAF_PREPOD, sqlite3_column_int(stmt, C_ID_KAF_PREPOD),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Удаление записи
void DeleteKafStroki ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_kaf_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_kaf_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_PREPOD, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Преподаватель WHERE [Код преподавателя]=");
        lenstr+=sprintf(str+lenstr, "%d", id_data);
        lenstr+=sprintf(str+lenstr, ";");
        ///ShowSQL(); // Тестовый вывод запроса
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
void SaveKaf1()
{

 char kaf_data[1000];
 char tel_data[1000];
 char zav_data[1000];
 int shifr_kaf_data=gtk_spin_button_get_value_as_int (gShifrKaf);
 strcpy(kaf_data, gtk_entry_get_text(GTK_ENTRY(gKaf)));
 strcpy(tel_data, gtk_entry_get_text(GTK_ENTRY(gTelefon)));
 strcpy(zav_data, gtk_entry_get_text(GTK_ENTRY(gZav)));

    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Кафедра SET [Шифр кафедры]=%d, ", shifr_kaf_data);
    lenstr+=sprintf(str+lenstr, "[Наименование кафедры]= '%s'", kaf_data);
    lenstr+=sprintf(str+lenstr, ", Телефон = '%s'", tel_data);
    lenstr+=sprintf(str+lenstr, ", Заведующий = '%s'", zav_data);
    lenstr+=sprintf(str+lenstr, ", [Фото заведующего] = '%s'", CurFoto);
    lenstr+=sprintf(str+lenstr, " WHERE [Код кафедры]=%d", CurKaf);
  ///  ShowSQL(); // Тестовый вывод запроса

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
G_MODULE_EXPORT void on_button27_clicked (GtkButton *button, gpointer label)
{
    AddKafStroki();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button28_clicked (GtkButton *button, gpointer label)
{
    DeleteKafStroki ();
}

// Кнопка Закрыть
G_MODULE_EXPORT void on_button29_clicked (GtkButton *button, gpointer label)
{
    SaveKaf1(); // Запись значений в БД
    ReloadKaf(CurKaf); // Обновление записей в окне кафедры
    gtk_widget_destroy (wKafStroki);
}


// Кнопка Выбрать фото
G_MODULE_EXPORT void on_button30_clicked (GtkButton *button, gpointer label)
{
    GtkWidget *dialog;

    dialog = gtk_file_chooser_dialog_new ("Open File",
                                          GTK_WINDOW(wKafStroki),
                                          GTK_FILE_CHOOSER_ACTION_OPEN,
                                          GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL,
                                          GTK_STOCK_OPEN, GTK_RESPONSE_ACCEPT,
                                          NULL);

    // Устанавливаем текущий каталог
    gtk_file_chooser_set_current_folder (GTK_FILE_CHOOSER (dialog), ".");
    if (gtk_dialog_run (GTK_DIALOG (dialog)) == GTK_RESPONSE_ACCEPT)
    {
        char *filename;

        filename = gtk_file_chooser_get_filename (GTK_FILE_CHOOSER (dialog));
        strcpy(CurFoto, filename);
        gtk_image_set_from_file (GTK_IMAGE(gFotoZav), CurFoto);
        g_free (filename);
    }

    gtk_widget_destroy (dialog);
}


// Вывод таблицы
void ShowKafStroki(int kaf)
{
    CurKaf = kaf;

    bKafStroki = gtk_builder_new ();
    gtk_builder_add_from_file (bKafStroki, "main.glade", NULL);
    wKafStroki = GTK_WIDGET(gtk_builder_get_object(bKafStroki, "wKafStroki"));
    liststore_kaf_stroki =  GTK_LIST_STORE(gtk_builder_get_object(bKafStroki, "liststore_kaf_stroki"));
    treeview_kaf_stroki =  GTK_TREE_VIEW(gtk_builder_get_object(bKafStroki, "treeview_kaf_stroki"));

    gShifrKaf = GTK_SPIN_BUTTON(gtk_builder_get_object(bKafStroki, "gShifrKaf"));
    gKaf = GTK_WIDGET(gtk_builder_get_object(bKafStroki, "gKaf"));
    gTelefon = GTK_WIDGET(gtk_builder_get_object(bKafStroki, "gTelefon"));
    gZav = GTK_WIDGET(gtk_builder_get_object(bKafStroki, "gZav"));
    gFotoZav = GTK_WIDGET(gtk_builder_get_object(bKafStroki, "gFotoZav"));

    gtk_window_set_default_size (GTK_WINDOW (wKafStroki), 700, 600);
    gtk_window_set_position(GTK_WINDOW(wKafStroki), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bKafStroki, NULL);

    LoadKaf1(kaf);
    if(LoadKafStroki())
    {
        ShowError();
    }
    gtk_widget_show_all(wKafStroki);
}
