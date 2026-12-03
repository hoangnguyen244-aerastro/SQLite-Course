#include "main.h"

// Структуры данных для виджета
GtkListStore        *liststore_group_stroki;     // Буфер таблицы
GtkTreeView         *treeview_group_stroki;      // Таблица
GtkTreeViewColumn   *column;    // Отображаемая колонка
GtkTreeIter         iter;       // Итератор таблицы (текущая строка)
GtkCellRenderer     *renderer;  // Рендер таблицы (текущая ячейка)

GtkSpinButton   *gShifrGr;
GtkSpinButton   *gKolSt;
GtkSpinButton   *gProhBallSt;

int CurGroup ; // Код текущей группы
double proh_ball_d; // Для сохранения среднего балла группы перед обновлением в таблице Группа
int KolStudGr ; // Для сохранения реального количества студентов в группе перед обновлением в таблице Группа

// Обозначения полей таблицы "Группа"
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};


// Обозначения полей таблицы "Студент"
enum
{
    C_ID_STUD, C_ID_GROUP_ST, C_NOMER_ZACHETKI, C_FIO, C_GOD_ROGD, C_ADRES, C_PROH_BALL_ST
};

// Поля для запроса подсчета среднего балла группы и реального количества студентов в группе
enum
{
    C_ID_GROUP1, C_PROH_BALL1, C_KOL_ST1
};


char* subString (const char* input, int offset, int len, char* dest)
{
    int input_len = strlen (input);
    if (offset + len > input_len)
    {
        return NULL;
    }
}

// Загрузка полей группы
int LoadGroup1(int group)
{

   char* SQL = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа WHERE [Код группы] =";

    sprintf(str, "%s%d",SQL, group);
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
    gtk_spin_button_set_value(gShifrGr,sqlite3_column_int(stmt, C_SHIFR_GR));
    gtk_spin_button_set_value(gKolSt,sqlite3_column_int(stmt, C_KOL_ST));
    gtk_spin_button_set_value(gProhBallSt,sqlite3_column_double(stmt, C_PROH_BALL));


    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Загрузка таблицы из БД в буфер виджета
int LoadGroupStroki()
{

    char* SQL = "SELECT Студент.[Код студента], Студент.[Код группы], Студент.[Номер зачетной книжки], Студент.ФИО, strftime('%d.%m.%Y', Студент.[Дата рождения]), \
                Студент.Адрес, Студент.[Проходной балл]FROM Студент JOIN Группа  ON Группа.[Код группы] = Студент.[Код группы] WHERE Студент.[Код группы]=";


     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurGroup);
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
        gtk_list_store_append (liststore_group_stroki, &iter);
        gtk_list_store_set (liststore_group_stroki, &iter,
                            C_ID_STUD, sqlite3_column_int(stmt, C_ID_STUD),
                            C_ID_GROUP_ST, sqlite3_column_int(stmt, C_ID_GROUP_ST),
                            C_NOMER_ZACHETKI, sqlite3_column_int(stmt, C_NOMER_ZACHETKI),
                            C_FIO, sqlite3_column_text(stmt, C_FIO),
                            C_GOD_ROGD,  sqlite3_column_text(stmt, C_GOD_ROGD),
                            C_ADRES,  sqlite3_column_text(stmt, C_ADRES),
                            C_PROH_BALL_ST,  sqlite3_column_text(stmt, C_PROH_BALL_ST),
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
G_MODULE_EXPORT void on_button20_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код группы
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_group_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_group_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_STUD, &id_data,
                            -1);
        ShowStrGroup(id_data);
    }
}

// Добавить запись
int AddGroupStroki()
{

   char CurDate[80];

    // Получение текущей даты
    time_t rawtime;
    struct tm * timeinfo;

    time ( &rawtime );  // текущая дата в секундах
    timeinfo = localtime ( &rawtime );
    strftime(CurDate, 80, "%Y-%m-%d", timeinfo);


       // Вставка новой записи в таблицу Студент
    char* SQL="INSERT INTO Студент ([Код группы], [Дата рождения]) VALUES (";

    sprintf(str, "%s%d,'%s')", SQL, CurGroup, CurDate);
   /// ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return 1;
    }

    // Получение последней вставленной строки

     char* SQL2 = "SELECT Студент.[Код студента], Студент.[Код группы], Студент.[Номер зачетной книжки], Студент.ФИО, strftime('%d.%m.%Y', Студент.[Дата рождения]), \
                Студент.Адрес, Студент.[Проходной балл]FROM Студент JOIN Группа  ON Группа.[Код группы] = Студент.[Код группы] ORDER BY [Код студента] DESC LIMIT 1";


    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, SQL2, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_append (liststore_group_stroki, &iter);
    gtk_list_store_set (liststore_group_stroki, &iter,
                            C_ID_STUD, sqlite3_column_int(stmt, C_ID_STUD),
                            C_ID_GROUP_ST, sqlite3_column_int(stmt, C_ID_GROUP_ST),
                            C_NOMER_ZACHETKI, sqlite3_column_int(stmt, C_NOMER_ZACHETKI),
                            C_FIO, sqlite3_column_text(stmt, C_FIO),
                            C_GOD_ROGD, sqlite3_column_text(stmt, C_GOD_ROGD),
                            C_ADRES,  sqlite3_column_text(stmt, C_ADRES),
                            C_PROH_BALL_ST,  sqlite3_column_text(stmt, C_PROH_BALL_ST),
                        -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Обновить запись о студенте
int ReloadGroup1(int CurStrGroup)
{
    GtkTreeIter iter;
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_group_stroki);

    gtk_tree_selection_get_selected (selection, NULL, &iter);

    char* SQL = "SELECT Студент.[Код студента], Студент.[Код группы], Студент.[Номер зачетной книжки], Студент.ФИО, strftime('%d.%m.%Y', Студент.[Дата рождения]), \
                Студент.Адрес, Студент.[Проходной балл]FROM Студент JOIN Группа  ON Группа.[Код группы] = Студент.[Код группы] WHERE Студент.[Код студента]=";


     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurStrGroup);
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

    gtk_list_store_set (liststore_group_stroki, &iter,
                            C_ID_STUD, sqlite3_column_int(stmt, C_ID_STUD),
                            C_ID_GROUP_ST, sqlite3_column_int(stmt, C_ID_GROUP_ST),
                            C_NOMER_ZACHETKI, sqlite3_column_int(stmt, C_NOMER_ZACHETKI),
                            C_FIO, sqlite3_column_text(stmt, C_FIO),
                            C_GOD_ROGD,  sqlite3_column_text(stmt, C_GOD_ROGD),
                            C_ADRES,  sqlite3_column_text(stmt, C_ADRES),
                            C_PROH_BALL_ST,  sqlite3_column_text(stmt, C_PROH_BALL_ST),
                            -1);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Обновить запись о среднем балле группы
int ReloadGroup2(int CurGroupStud)
{
    Proh_Ball_Gr(CurGroupStud); // Подсчитываем средний балл группы
    UpdateProh_Ball_Gr(CurGroupStud); // Обновляем средний балл группы
    LoadGroup1(CurGroupStud); // Перезагружаем главную чсать формы

}

// Удаление записи
void DeleteGroupStroki ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_group_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_group_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_STUD, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Студент WHERE [Код студента]=");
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
void SaveGroup()
{

   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    int shifr_data=gtk_spin_button_get_value_as_int (gShifrGr);
    int kol_data=gtk_spin_button_get_value_as_int (gKolSt);

    double proh_ball_data = gtk_spin_button_get_value(gProhBallSt); // Переменная для вывода значения проходного балла как REAL

    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Группа SET [Шифр группы]=%d, ", shifr_data);
    lenstr+=sprintf(str+lenstr, "[Количество студентов]= %d, ", kol_data);
    lenstr+=sprintf(str+lenstr, "[Проходной балл]= %.2f", proh_ball_data);
    lenstr+=sprintf(str+lenstr, " WHERE [Код группы]=%d", CurGroup);

   /// ShowSQL(); // Тестовый вывод запроса

    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return;
    }
    sqlite3_finalize(stmt);
}

// Кнопка Добавить
G_MODULE_EXPORT void on_button21_clicked (GtkButton *button, gpointer label)
{
    AddGroupStroki();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button24_clicked (GtkButton *button, gpointer label)
{
    DeleteGroupStroki ();
}

// Кнопка Закрыть
G_MODULE_EXPORT void on_button22_clicked (GtkButton *button, gpointer label)
{
    SaveGroup(); // Запись значений в БД
    ReloadGroup(CurGroup); // Обновление записи в окне Накладные
    gtk_widget_destroy (wGroupStroki);
}


// Обновление проходного балла группы
int UpdateProh_Ball_Gr(int group)
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    // Обновляем проходной балл группы
 char* SQL = "UPDATE Группа SET [Проходной балл] = ";

    char* SQL2 = ", [Количество студентов] = ";
    char* SQL3 = " WHERE [Код группы] =";
    int lenst=0;
    int lenst1=0;
    lenst = sprintf(str, "%s%.2f",SQL, proh_ball_d);
    lenst1 = sprintf(str+lenst, "%s%d",SQL2, KolStudGr);
    sprintf(str+lenst+lenst1, "%s%d",SQL3, group);


  ///ShowSQL(); // Тестовый вывод запроса

          // Записываем в БД
        if (sqlite3_exec(db, str, 0, 0, &err))
        {
            sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
            ShowSQL(); // Тестовый вывод запроса
            sqlite3_free(err);
            return;
        }
}


// Подсчет проходного балла группы
int Proh_Ball_Gr(int group)
{
   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

     // Подсчитываем проходной балл группы и реальное число студентов в группе
     char* SQL = "SELECT [Код группы], Avg([Проходной балл]), Count(*) \
                  FROM Студент \
                  WHERE [Код группы] =";

        char* SQL2 = " GROUP BY [Код группы]";
        int lenstr=0;
        lenstr = sprintf(str, "%s%d",SQL, group);
        sprintf(str+lenstr, "%s",SQL2);

   /// ShowSQL(); // Тестовый вывод запроса

     // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса
    rc = sqlite3_step(stmt);

     // Сохранение значения проходного балла

   proh_ball_d = sqlite3_column_double(stmt, C_PROH_BALL1); // Переменная для вывода значения проходного балла как REAL

    // Сохранение числа студентов в группе

    KolStudGr = sqlite3_column_int(stmt, C_KOL_ST1);

    sqlite3_finalize(stmt);
    return 0;
}



// Вывод таблицы
void ShowGroupStroki(int group)
{
    CurGroup = group;

    bGroupStroki = gtk_builder_new ();
    gtk_builder_add_from_file (bGroupStroki, "main.glade", NULL);
    wGroupStroki = GTK_WIDGET(gtk_builder_get_object(bGroupStroki, "wGroupStroki"));
    liststore_group_stroki =  GTK_LIST_STORE(gtk_builder_get_object(bGroupStroki, "liststore_group_stroki"));
    treeview_group_stroki =  GTK_TREE_VIEW(gtk_builder_get_object(bGroupStroki, "treeview_group_stroki"));

    gShifrGr = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroki, "gShifrGr"));
    gKolSt = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroki, "gKolSt"));
    gProhBallSt = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroki, "gProhBallSt"));

    gtk_window_set_default_size (GTK_WINDOW (wGroupStroki), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wGroupStroki), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bGroupStroki, NULL);

    Proh_Ball_Gr(group); // Подсчитываем средний балл группы
    UpdateProh_Ball_Gr(group); // Обновляем средний балл группы

    LoadGroup1(group);
    if(LoadGroupStroki())
    {
        ShowError();
    }
    gtk_widget_show_all(wGroupStroki);
}
