#include "main.h"

// Структуры данных для виджета
GtkListStore        *liststore_usp_stroka;     // Буфер таблицы
GtkTreeView         *treeview_usp_stroka;      // Таблица Успеваемость
GtkTreeViewColumn   *column;    // Отображаемая колонка
GtkTreeIter         iter;       // Итератор таблицы (текущая строка)
GtkCellRenderer     *renderer;  // Рендер таблицы (текущая ячейка)

double CurSt; // Позиция по горизонтали строки вывода отчета ведомости успеваемости

double proh_ball_student; // Для сохранения среднего балла студента перед обновлением в таблице Студент
double proh_ball_predmet; // Для сохранения среднего балла по предмету перед обновлением в таблице Изучение

int shifr_gr_data;
char predmet_data[1000];
char fio_prepod_data[1000];
char vid_control_data[1000];

GtkSpinButton   *gShifrGr;
GtkWidget       *gPredmet;
GtkWidget       *gFIO_Prepod;
GtkWidget       *gVid_Kontrol;

char* str5; // текущее значение вида занятий (лек, пр)

 int CurUsp ; // Код успеваемости для текущей группы

 char VidZan[1000];
 char VidKontrol[1000];

// Обозначения полей таблицы "Изучение"
enum
{
    C_ID_IZUCH, C_SHIFR_GR, C_PREDMET, C_FIO_PREPOD, C_VID_ZAN
};


// Обозначения полей таблицы "Успеваемость"
enum
{
    C_ID_USP, C_ID_IZUCH1,  C_ID_STUD,  C_FIO_STUD, C_OCENKA
};

// Обозначения полей для подсчета количества оценок
enum
{
    C_OCENKA_GR, C_COUNT_STUD
};

// Поля для запроса подсчета среднего балла студента
enum
{
    C_ID_STUD1, C_OCENKA1
};

// Поля для запроса подсчета среднего балла по предмету
enum
{
    C_ID_IZUCH2, C_OCENKA2
};

// Загрузка полей в главную часть формы
int LoadUsp2(int usp)
{

    char* SQL = "SELECT [Код изучения], [Шифр группы], [Наименование предмета], ФИО, [Вид занятий]\
                FROM Преподаватель JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                JOIN Группа ON Группа.[Код группы] = iz.[Код группы]\
                WHERE [Код изучения]=";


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


     // Вывод предмета
    if (strlen(sqlite3_column_text(stmt, C_PREDMET)) >0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_PREDMET));

    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gPredmet),str);

        // Вывод преподавателя
    if (strlen(sqlite3_column_text(stmt, C_FIO_PREPOD))>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_FIO_PREPOD));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gFIO_Prepod),str);

     // Получение вида занятий
    if (strlen(sqlite3_column_text(stmt, C_VID_ZAN))>0)
    {

        sprintf(VidZan, "%s",sqlite3_column_text(stmt, C_VID_ZAN));
    }
    else
    {
        sprintf(VidZan, "(вид занятий не указан)");
    }

char* str1 = "лек";
char* str2 = "пр";
char* str3 = "кр";
char* str4 = "вид занятий не указан";

    // Вывод вида контроля
        if(strcmp(VidZan,str1) == 0)
        {
            sprintf(VidKontrol, "экзамен");
            str5=str1;
        }

        if(strcmp(VidZan,str2) == 0)
        {
            sprintf(VidKontrol, "зачет");
            str5=str2;
        }

        if(strcmp(VidZan,str3) == 0)
        {
           sprintf(VidKontrol, "курсовая работа");
           str5=str3;
        }
         if(strcmp(VidZan,str4) == 0)
        {
           sprintf(VidKontrol, "не указан");
           str5=str4;
        }
         gtk_entry_set_text(GTK_ENTRY(gVid_Kontrol),VidKontrol);

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);
    return 0;
}


// Загрузка таблицы из БД в буфер виджета
int LoadUspStroka()
{

  char* SQL = "SELECT [Код успеваемости], Успеваемость.[Код изучения], Успеваемость.[Код студента], \
              Студент.ФИО, Успеваемость.Оценка  \
                FROM Студент \
                JOIN Успеваемость ON Студент.[Код студента] = Успеваемость.[Код студента] \
                JOIN Изучение ON Изучение.[Код изучения] = Успеваемость.[Код изучения] \
                WHERE Успеваемость.[Код изучения]=";


    char* SQL2 = " AND Изучение.[Вид занятий]=";
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurUsp);
    sprintf(str+lenstr, "%s'%s'",SQL2, str5);


      // Готовим SQL-запрос
 ///  ShowSQL(); // Тестовый вывод запроса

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
        gtk_list_store_append (liststore_usp_stroka, &iter);
        gtk_list_store_set (liststore_usp_stroka, &iter,
                            C_ID_USP, sqlite3_column_int(stmt, C_ID_USP),
                            C_ID_IZUCH1, sqlite3_column_int(stmt, C_ID_IZUCH1),
                            C_ID_STUD, sqlite3_column_int(stmt, C_ID_STUD),
                            C_FIO_STUD, sqlite3_column_text(stmt, C_FIO_STUD),
                            C_OCENKA, sqlite3_column_text(stmt, C_OCENKA),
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


// Загрузка таблицы из БД в буфер виджета после нажатия на кнопку Добавить
int LoadUspStroka1()
{
    // Отображаем новые вставленные записи в буфере таблицы
 char* SQL = "SELECT [Код успеваемости], Успеваемость.[Код изучения], Успеваемость.[Код студента], \
              Студент.ФИО, Успеваемость.Оценка  \
                FROM Студент \
                JOIN Успеваемость ON Студент.[Код студента] = Успеваемость.[Код студента] \
                JOIN Изучение ON Изучение.[Код изучения] = Успеваемость.[Код изучения] \
                WHERE [Группа добавлена]=0 AND Успеваемость.[Код изучения]=";


    char* SQL2 = " AND Изучение.[Вид занятий]=";
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurUsp);
    sprintf(str+lenstr, "%s'%s'",SQL2, str5);

  /// ShowSQL(); // Тестовый вывод запроса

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
        gtk_list_store_append (liststore_usp_stroka, &iter);
        gtk_list_store_set (liststore_usp_stroka, &iter,
                            C_ID_USP, sqlite3_column_int(stmt, C_ID_USP),
                            C_ID_IZUCH1, sqlite3_column_int(stmt, C_ID_IZUCH1),
                            C_ID_STUD, sqlite3_column_int(stmt, C_ID_STUD),
                            C_FIO_STUD, sqlite3_column_text(stmt, C_FIO_STUD),
                            C_OCENKA, sqlite3_column_text(stmt, C_OCENKA),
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

// Обновление среднего балла по предмету в таблице Изучение
int UpdateProh_Ball_Predmet(int izuch_data)
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    // Обновляем средний балл группы по предмету в таблице Изучение
 char* SQL = "UPDATE Изучение SET [Средний балл группы] = ";

        char* SQL2 = " WHERE [Код изучения] =";
        int lenstr=0;
        lenstr = sprintf(str, "%s%.2f",SQL, proh_ball_predmet);
        sprintf(str+lenstr, "%s%d",SQL2, izuch_data);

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


// Подсчет среднего балла по предмету
int Proh_Ball_Predmet(int izuch_data)
{
   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

     // Подсчитываем средний балл группы по предмету
     char* SQL = "SELECT [Код изучения], Avg(Оценка) \
                  FROM Успеваемость \
                  WHERE [Код изучения] =";

        char* SQL2 = " GROUP BY [Код изучения]";
        int lenstr=0;
        lenstr = sprintf(str, "%s%d",SQL, izuch_data);
        sprintf(str+lenstr, "%s",SQL2);

 ///ShowSQL(); // Тестовый вывод запроса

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

    proh_ball_predmet = sqlite3_column_double(stmt, C_OCENKA2); // Переменная для вывода значения проходного балла как REAL

    sqlite3_finalize(stmt);
    return 0;
}

// Обновление среднего балла студента
int UpdateProh_Ball_Student(int student_data)
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    // Обновляем проходной балл студента
 char* SQL = "UPDATE Студент SET [Проходной балл] = ";

        char* SQL2 = " WHERE [Код студента] = ";
        int lenstr=0;
        lenstr = sprintf(str, "%s%.2f",SQL, proh_ball_student);
        sprintf(str+lenstr, "%s%d",SQL2, student_data);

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


// Подсчет среднего балла студента
int Proh_Ball_Student(int student_data)
{
   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

     // Подсчитываем средний балл студента
     char* SQL = "SELECT [Код студента], Avg(Оценка) \
                  FROM Успеваемость \
                  WHERE [Код студента] =";

        char* SQL2 = " GROUP BY [Код студента]";
        int lenstr=0;
        lenstr = sprintf(str, "%s%d",SQL, student_data);
        sprintf(str+lenstr, "%s",SQL2);

   ///ShowSQL(); // Тестовый вывод запроса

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

     // Сохранение значения среднего балла

   proh_ball_student = sqlite3_column_double(stmt, C_OCENKA1); // Переменная для вывода значения среднего балла как REAL

    sqlite3_finalize(stmt);
    return 0;
}


// Сохранение текущей строки в таблицу
void SaveStrUsp()
{
    GtkTreeModel *model;
    GtkTreeIter iter;

    model = gtk_tree_view_get_model (treeview_usp_stroka);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp_stroka);
    gtk_tree_selection_get_selected (selection, NULL, &iter);

    gint   usp_data;
    gint   izuch_data;
    gint   student_data;
    gchar *ocenka_data;

    gtk_tree_model_get (model, &iter,
                        C_ID_USP, &usp_data,
                        C_ID_IZUCH1, &izuch_data,
                        C_ID_STUD, &student_data,
                        C_OCENKA, &ocenka_data,
                        -1);

    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Успеваемость SET Оценка=");
    lenstr+=sprintf(str+lenstr, "'%s' WHERE [Код успеваемости]=%d", ocenka_data, usp_data);
    lenstr+=sprintf(str+lenstr, ";");
  ///ShowSQL(); // Тестовый вывод запроса
    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return;
    }

    g_free (ocenka_data);

    // Расчет и обновление среднего балла студента
    Proh_Ball_Student(student_data);
    UpdateProh_Ball_Student(student_data);

    // Расчет и обновление среднего балла по предмету
    Proh_Ball_Predmet(izuch_data);
    UpdateProh_Ball_Predmet(izuch_data);

}

G_MODULE_EXPORT void on_cellrenderertext52_edited(GtkCellRendererText *renderer, gchar *path, gchar *new_text, gpointer data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;
    model = gtk_tree_view_get_model (treeview_usp_stroka);
    if (gtk_tree_model_get_iter_from_string(model, &iter, path))
    {
        gtk_list_store_set(GTK_LIST_STORE (model), &iter, C_OCENKA, new_text, -1 );
    }

    SaveStrUsp();
}


// Добавить запись
int AddUspStroka()
{

       // Вставка новых записей в таблицу Успеваемость
    char* SQL="INSERT INTO Успеваемость([Код изучения],[Код студента]) \
                SELECT [Код изучения],[Код студента] \
                FROM Студент JOIN Изучение ON Студент.[Код группы] = Изучение.[Код группы] \
                WHERE [Группа добавлена]=0 AND Изучение.[Код изучения]=";

    sprintf(str, "%s%d", SQL, CurUsp);
   /// ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_free(err);
        return 1;
    }

    LoadUspStroka1();

    // Обновление в таблице Изучение
    char* SQL2="UPDATE Изучение SET [Группа добавлена]=1 \
                WHERE [Группа добавлена]=0 AND Изучение.[Код изучения]=";


    sprintf(str, "%s%d", SQL2, CurUsp);
   /// ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_free(err);
        return 1;
    }

}

// Удаление записи
void DeleteUspStroka()
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model (treeview_usp_stroka);
    GtkTreeSelection *selection = gtk_tree_view_get_selection (treeview_usp_stroka);

    if (gtk_tree_selection_get_selected (selection, NULL, &iter))
    {
        gint id_data;

        // Получение кода
        gtk_tree_model_get (model, &iter,
                            C_ID_USP, &id_data,
                            -1);

        // Удаление строки из буфера
        gtk_list_store_remove (GTK_LIST_STORE (model), &iter);

        // Удаление записи из БД
        lenstr = 0;
        lenstr+=sprintf(str, "DELETE FROM Успеваемость WHERE [Код успеваемости]=");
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

// Вывод итогов ведомости на печать

static void DrawPageVedomost1(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

     CurSt += 10.0; // Переходим на следующую строку

    // Выводим текст "Итого"
    cairo_move_to (cr, 33.0, CurSt);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_show_text (cr, "Итого:");
    cairo_stroke(cr);


    CurSt += 5.0; // Переходим на следующую строку

    int Cur5;
    int Cur4;
    int Cur3;
    int Cur2;

     // Выводим текст "Отлично"

        cairo_move_to (cr, 33.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_show_text (cr, "Отлично ______________________");
        cairo_stroke(cr);

   // Запоминаем позицию пятерок по горизонтали
        Cur5 = CurSt;

    CurSt += 5.0; // Переходим на следующую строку

        // Выводим текст "Хорошо"

        cairo_move_to (cr, 33.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_show_text (cr, "Хорошо _______________________");
        cairo_stroke(cr);

    // Запоминаем позицию четверок по горизонтали
        Cur4 = CurSt;

    CurSt += 5.0; // Переходим на следующую строку

    // Выводим текст "Удовлетворительно"

        cairo_move_to (cr, 33.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_show_text (cr, "Удовлетворительно _____________ ");
        cairo_stroke(cr);

    // Запоминаем позицию троек по горизонтали
        Cur3 = CurSt;

    CurSt += 5.0; // Переходим на следующую строку

    // Выводим текст "Неудовлетворительно"

        cairo_move_to (cr, 33.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_show_text (cr, "Неудовлетворительно ___________ ");
        cairo_stroke(cr);

    // Запоминаем позицию троек по горизонтали
        Cur2 = CurSt;

    CurSt += 15.0; // Переходим на следующую строку

       // Выводим текст "Подпись преподавателя"
    cairo_move_to (cr, 15.0, CurSt);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_show_text (cr, "Подпись преподавателя __________________");
    cairo_stroke(cr);



 char* SQL = "SELECT Успеваемость.Оценка, count(Успеваемость.[Код студента]) \
                FROM Студент \
                JOIN Успеваемость ON Студент.[Код студента] = Успеваемость.[Код студента] \
                JOIN Изучение ON Изучение.[Код изучения] = Успеваемость.[Код изучения] \
                WHERE Успеваемость.[Код изучения]=";

    char* SQL2 = " AND Изучение.[Вид занятий]=";
    char* SQL3 = " GROUP BY Успеваемость.[Оценка] ORDER BY Успеваемость.[Оценка] DESC";
    int lenst=0;
    int lenst1=0;
    lenst = sprintf(str, "%s%d",SQL, CurUsp);
    lenst1 = sprintf(str+lenst, "%s'%s'",SQL2, str5);
    sprintf(str+lenst+lenst1, "%s",SQL3);

 ///ShowSQL(); // Тестовый вывод запроса

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 3;
    }

      // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {


    char* s5 = "5";
    char* s4 = "4";
    char* s3 = "3";
    char* s2 = "2";


    if(sqlite3_column_type(stmt, C_OCENKA_GR) != SQLITE_NULL)
    {

        // Проверка оценки
        if (strcmp(sqlite3_column_text(stmt, C_OCENKA_GR),s5) == 0)
        {
            sprintf(buf, "%d", sqlite3_column_int(stmt, C_COUNT_STUD));
            CurSt = Cur5;
        }
       if (strcmp(sqlite3_column_text(stmt, C_OCENKA_GR),s4) == 0)
        {
            sprintf(buf, "%d", sqlite3_column_int(stmt, C_COUNT_STUD));
            CurSt = Cur4;
        }

       if (strcmp(sqlite3_column_text(stmt, C_OCENKA_GR),s3) == 0)
        {
            sprintf(buf, "%d", sqlite3_column_int(stmt, C_COUNT_STUD));
            CurSt = Cur3;
        }

        if (strcmp(sqlite3_column_text(stmt, C_OCENKA_GR),s2) == 0)
        {
            sprintf(buf, "%d", sqlite3_column_int(stmt, C_COUNT_STUD));
            CurSt = Cur2;
        }

    }
        // Выводим количество оценок
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 95.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        cairo_show_text (cr, buf);
        cairo_stroke(cr);
    }

    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 4;
    }

    sqlite3_finalize(stmt);
    return 0;
}




// Вывод ведомости на печать

static void DrawPageVedomost(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{

    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    shifr_gr_data = gtk_spin_button_get_value_as_int (gShifrGr);
    strcpy(predmet_data, gtk_entry_get_text(GTK_ENTRY(gPredmet)));
    strcpy(fio_prepod_data, gtk_entry_get_text(GTK_ENTRY(gFIO_Prepod)));
    strcpy(vid_control_data, gtk_entry_get_text(GTK_ENTRY(gVid_Kontrol)));

    char CurDate[80];
    char CurDate1[80];

    // Получение текущей даты
    time_t rawtime;
    struct tm * timeinfo;

    time ( &rawtime );  // текущая дата в секундах
    timeinfo = localtime ( &rawtime );
    strftime(CurDate, 80, "%d.%m.%Y", timeinfo);


    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Экзаменационная ведомость");
    cairo_stroke(cr);

    // Выводим поле "Предмет"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Название предмета - %s", predmet_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Группа"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 25.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Группа - %d", shifr_gr_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Преподаватель"
    cairo_move_to (cr, 10.0, 30.0);
    sprintf(buf, "Преподаватель - %s", fio_prepod_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Вид сдачи"
    cairo_move_to (cr, 10.0, 35.0);
    sprintf(buf, "Вид сдачи - %s", vid_control_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Даты"
    cairo_move_to (cr, 10.0, 40.0);
    sprintf(buf, "Дата - %s", CurDate);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

     char* SQL = "SELECT [Код успеваемости], Успеваемость.[Код изучения], Успеваемость.[Код студента], \
              Студент.ФИО, Успеваемость.Оценка  \
                FROM Студент \
                JOIN Успеваемость ON Студент.[Код студента] = Успеваемость.[Код студента] \
                JOIN Изучение ON Изучение.[Код изучения] = Успеваемость.[Код изучения] \
                WHERE Успеваемость.[Код изучения]=";


    char* SQL2 = " AND Изучение.[Вид занятий]=";
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurUsp);
    sprintf(str+lenstr, "%s'%s'",SQL2, str5);

  ///ShowSQL(); // Тестовый вывод запроса

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выводим шапку таблицы
    cairo_set_line_width (cr, 1.0);
    cairo_move_to (cr, 10.0, 45.0);
    cairo_line_to (cr, 250, 45);
    cairo_stroke (cr);
    cairo_move_to (cr, 12.0, 51.0);
    sprintf(buf, "№ п/п     Фамилия И.О.         Отметка о сдаче            Подпись преподавателя");
    cairo_show_text (cr, buf);
    cairo_stroke(cr);
    cairo_move_to (cr, 10.0, 53.0);
    cairo_line_to (cr, 250.0, 53.0);
    cairo_stroke (cr);

    CurSt = 60.0;
    int i=1; // счетчик студентов по порядку

    // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {

        // Выводим номер студента по порядку
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 15.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%d", i);
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим ФИО студента
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 33.0, CurSt);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_FIO_STUD));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

         // Выводим оценку
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 95.0, CurSt);
        cairo_set_font_size (cr, 5.0);
     //   if (atoi(sqlite3_column_text(stmt, C_OCENKA))>0) // Вывод оценки, если это поле не нуль (ОЦЕНКА число)
       if( sqlite3_column_type(stmt, C_OCENKA) != SQLITE_NULL) // Проверка поля Оценка на NULL
     {

           if (strlen(sqlite3_column_text(stmt, C_OCENKA)) >0) // Вывод оценки, если это поле не пустое (ОЦЕНКА текст)
            {
                 sprintf(buf, "%s", sqlite3_column_text(stmt, C_OCENKA));
            }
            else
            {
                sprintf(buf, "");
            }
     }
     else
     {
            sprintf(buf, "");
     }
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        i++; // Наращиваем номер студента по порядку

        CurSt += 5.0; // Переходим на следующую строку

    }

    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 4;
    }

    sqlite3_finalize(stmt);
    return 0;

 }


// Печать ведомости
void PrintVedomost()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageVedomost), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageVedomost1), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wUspStroka), NULL);
}


// Кнопка Печать
G_MODULE_EXPORT void on_button50_clicked (GtkButton *button, gpointer label)
{
   PrintVedomost();
}

// Кнопка Добавить
G_MODULE_EXPORT void on_button51_clicked (GtkButton *button, gpointer label)
{
    AddUspStroka();
}


// Кнопка Удалить
G_MODULE_EXPORT void on_button52_clicked (GtkButton *button, gpointer label)
{
    DeleteUspStroka ();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button53_clicked (GtkButton *button, gpointer label)
{
    ReloadUsp1(CurUsp); // Обновление записи в предыдущем окне
    gtk_widget_destroy (wUspStroka);
}


// Вывод таблицы
void ShowStrUsp(int usp)
{
    CurUsp = usp;

    bUspStroka = gtk_builder_new ();
    gtk_builder_add_from_file (bUspStroka, "main.glade", NULL);
    wUspStroka = GTK_WIDGET(gtk_builder_get_object(bUspStroka, "wUspStroka"));
    liststore_usp_stroka =  GTK_LIST_STORE(gtk_builder_get_object(bUspStroka, "liststore_usp_stroka"));
    treeview_usp_stroka =  GTK_TREE_VIEW(gtk_builder_get_object(bUspStroka, "treeview_usp_stroka"));

    gShifrGr = GTK_SPIN_BUTTON(gtk_builder_get_object(bUspStroka, "gShifrGr2"));
    gPredmet = GTK_ENTRY(gtk_builder_get_object(bUspStroka, "entry2"));
    gFIO_Prepod = GTK_ENTRY(gtk_builder_get_object(bUspStroka, "entry3"));
    gVid_Kontrol = GTK_ENTRY(gtk_builder_get_object(bUspStroka, "entry4"));

    gtk_window_set_default_size (GTK_WINDOW (wUspStroka), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wUspStroka), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bUspStroka, NULL);

    LoadUsp2(usp);
    if(LoadUspStroka())
    {
        ShowError();
    }
    gtk_widget_show_all(wUspStroka);
}
