#include "main.h"

// Структуры данных для виджета
GtkListStore        *liststore_plan_stroki;     // Буфер таблицы
GtkTreeView         *treeview_plan_stroki;      // Таблица
GtkTreeViewColumn   *column;    // Отображаемая колонка
GtkTreeIter         iter;       // Итератор таблицы (текущая строка)
GtkCellRenderer     *renderer;  // Рендер таблицы (текущая ячейка)

GtkSpinButton   *gShifrGr;
GtkSpinButton   *gKolSt;
GtkSpinButton   *gProhBallSt;

int CurPlan ; // Код плана для текущей группы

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
int LoadPlan1(int plan)
{

   char* SQL = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа WHERE [Код группы] =";

    sprintf(str, "%s%d",SQL, plan);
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
    gtk_spin_button_set_value(gKolSt,sqlite3_column_int(stmt, C_KOL_ST));
    gtk_spin_button_set_value(gProhBallSt,sqlite3_column_double(stmt, C_PROH_BALL));


    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}

// Загрузка таблицы из БД в буфер виджета
int LoadPlanStroki()
{

  char* SQL = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                WHERE [Код группы]=";

      // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurPlan);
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
        gtk_list_store_append (liststore_plan_stroki, &iter);
        gtk_list_store_set (liststore_plan_stroki, &iter,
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
G_MODULE_EXPORT void on_button36_clicked (GtkButton *button, gpointer label)
{
    // Определяем текущий код плана
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_plan_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_plan_stroki);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;
        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_IZUCH, &id_data,
                            -1);
        ShowStrPlan(id_data);
    }
}

// Добавить запись
int AddPlanStroki()
{

       // Вставка новой записи в таблицу Изучение
    char* SQL="INSERT INTO Изучение ([Код группы], [Код предмета], [Код преподавателя]) VALUES (";

    sprintf(str, "%s%d,%d,%d)", SQL, CurPlan, 9, 27);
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

    gtk_list_store_append (liststore_plan_stroki, &iter);
    gtk_list_store_set (liststore_plan_stroki, &iter,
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
int ReloadPlan1(int CurStrPlan)
{
    GtkTreeIter iter;
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_plan_stroki);

    gtk_tree_selection_get_selected (selection, NULL, &iter);


    char* SQL = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                WHERE [Код изучения]=";

     // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurStrPlan);
  /// ShowSQL(); // Тестовый вывод запроса

       // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса и запись в буфер таблицы
    rc = sqlite3_step(stmt);

    gtk_list_store_set (liststore_plan_stroki, &iter,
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
void DeletePlanStroki ()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_plan_stroki);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_plan_stroki);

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
void SavePlan()
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    int shifr_data=gtk_spin_button_get_value_as_int (gShifrGr);
    int kol_data=gtk_spin_button_get_value_as_int (gKolSt);

    double proh_ball_data = gtk_spin_button_get_value(gProhBallSt); // Переменная для вывода значения проходного балла как REAL

     // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Группа SET [Шифр группы]=%d, ", shifr_data);
    lenstr+=sprintf(str+lenstr, "[Количество студентов]= %d", kol_data);
    lenstr+=sprintf(str+lenstr, "[Проходной балл]= %.2f", proh_ball_data);
    lenstr+=sprintf(str+lenstr, " WHERE [Код группы]=%d", CurPlan);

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
G_MODULE_EXPORT void on_button37_clicked (GtkButton *button, gpointer label)
{
    AddPlanStroki();
}

// Кнопка Удалить
G_MODULE_EXPORT void on_button38_clicked (GtkButton *button, gpointer label)
{
    DeletePlanStroki ();
}

// Кнопка Закрыть
G_MODULE_EXPORT void on_button39_clicked (GtkButton *button, gpointer label)
{
    SavePlan(); // Запись значений в БД
    ReloadPlan(CurPlan); // Обновление записи в окне Изучение предметов в группе
    gtk_widget_destroy (wPlanStroki);
}


// Вывод таблицы
void ShowPlanStroki(int plan)
{
    CurPlan = plan;

    bPlanStroki = gtk_builder_new ();
    gtk_builder_add_from_file (bPlanStroki, "main.glade", NULL);
    wPlanStroki = GTK_WIDGET(gtk_builder_get_object(bPlanStroki, "wPlanStroki"));
    liststore_plan_stroki =  GTK_LIST_STORE(gtk_builder_get_object(bPlanStroki, "liststore_plan_stroki1"));
    treeview_plan_stroki =  GTK_TREE_VIEW(gtk_builder_get_object(bPlanStroki, "treeview_plan_stroki1"));

    gShifrGr = GTK_SPIN_BUTTON(gtk_builder_get_object(bPlanStroki, "gShifrGr"));
    gKolSt = GTK_SPIN_BUTTON(gtk_builder_get_object(bPlanStroki, "gKolSt"));
    gProhBallSt = GTK_SPIN_BUTTON(gtk_builder_get_object(bPlanStroki, "gProhBallSt2"));


    gtk_window_set_default_size (GTK_WINDOW (wPlanStroki), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wPlanStroki), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bPlanStroki, NULL);

    LoadPlan1(plan);
    if(LoadPlanStroki())
    {
        ShowError();
    }
    gtk_widget_show_all(wPlanStroki);
}
