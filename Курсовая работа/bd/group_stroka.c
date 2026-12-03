/*******************************
Ввод строки группы (студент)
*********************************/
#include "main.h"

int CurStrGroup;
int CurGroupStud;  // Сохранение значения номера группы текущего студента для вывода на печать списка группы
int CurGroupShifr; // Сохранение значения шифра группы текущего студента для вывода на печать списка группы
double CurS; // Номер строки для вывода на печать списка группы

char CurDate[256];
char fio_data[1000];
char adres_data[1000];

double proh_ball_st; // Для сохранения среднего балла студента, рассчитанного при открытии формы

int StrInPage1 = 50;  // Студентов на странице
int Pages1=0;        // Число страниц

char stroka_data[1000];
int id_group_data;
int group_data;

GtkWidget       *gStrGroup;
GtkSpinButton   *gDay;
GtkSpinButton   *gMonth;
GtkSpinButton   *gYear;
GtkWidget       *gFIO;
GtkWidget       *gAdress;
GtkSpinButton   *gZachetka;
GtkSpinButton   *gProhBall;


// Поля таблицы "Строки таблицы Студент"
enum
{
     C_ID_STUD, C_SHIFR_GR1, C_ID_GROUP_ST, C_NOMER_ZACHETKI, C_FIO, C_GOD_ROGD, C_ADRES, C_PROH_BALL_ST
};

// Обозначения полей таблицы "Группа"
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};

// Обозначения полей вывода на печать списка группы
enum
{
    C_GROUP, C_FIO_STUD, C_DATA_ROGD, C_BALL
};


// Обозначения полей вывода на печать итогов списка группы
enum
{
    C_GROUP1, C_BALL1
};

// Поля для запроса подсчета среднего балла студента
enum
{
    C_ID_STUD1, C_PROH_BALL_ST1
};


// Загрузка строки группы (студент)
int LoadStrGroup(int StrGroup)
{
     char* SQL = "SELECT [Код студента], Группа.[Шифр группы], Студент.[Код группы], [Номер зачетной книжки], \
                ФИО, [Дата рождения], Адрес, Студент.[Проходной балл] \
                FROM Студент JOIN Группа ON Студент.[Код группы] = Группа.[Код группы] WHERE [Код студента]=";


    // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, StrGroup);
    ///ShowSQL(); // Тестовый вывод запроса

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выполнение SQL-запроса
    rc = sqlite3_step(stmt);

    // Запись в виджеты
     gtk_spin_button_set_value(gZachetka,sqlite3_column_int(stmt, C_NOMER_ZACHETKI));
    // gtk_spin_button_set_value(gProhBall,sqlite3_column_double(stmt, C_PROH_BALL_ST)); // Записываем значение среднего балла студента из БД

    gtk_spin_button_set_value(gProhBall, proh_ball_st); // Записываем рассчитанное при открытии формы значение среднего балла студента

     // Сохранение значения номера и шифра группы текущего студента для вывода на печать списка группы
     CurGroupStud = sqlite3_column_int(stmt, C_ID_GROUP_ST);
     CurGroupShifr = sqlite3_column_int(stmt, C_SHIFR_GR1);

    // Вывод ФИО
    if (sqlite3_column_text(stmt, C_FIO)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_FIO));
    }
    else
    {
        sprintf(str, "");
    }
    gtk_entry_set_text(GTK_ENTRY(gFIO),str);

     // Вывод Адреса
    if (sqlite3_column_text(stmt, C_ADRES)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_ADRES));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gAdress),str);


    char buf[100];
    char buf2[100];
    sprintf(buf,"%s", sqlite3_column_text(stmt, C_GOD_ROGD));

    // Получаем день
    memcpy( buf2, &buf[8], 2 );
    buf2[2] = '\0';
    gtk_spin_button_set_value(gDay, atoi(buf2));
    // Получаем месяц
    memcpy( buf2, &buf[5], 2 );
    buf2[2] = '\0';
    gtk_spin_button_set_value(gMonth,atoi(buf2));
    // Получаем год
    strncpy(buf2, buf, 4);
    buf2[4] = '\0';
    gtk_spin_button_set_value(gYear,atoi(buf2));

    sqlite3_finalize(stmt);
    return 0;
}


// Сохранение записи
void SaveGroupStroka()
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    int zachetka_data = gtk_spin_button_get_value_as_int (gZachetka);
    int day_data=gtk_spin_button_get_value_as_int (gDay);
    int month_data=gtk_spin_button_get_value_as_int (gMonth);
    int year_data=gtk_spin_button_get_value_as_int (gYear);

    sprintf(CurDate,"%4d-%02d-%02d", year_data, month_data, day_data);

    strcpy(fio_data, gtk_entry_get_text(GTK_ENTRY(gFIO)));
    strcpy(adres_data, gtk_entry_get_text(GTK_ENTRY(gAdress)));
    double proh_ball_data2 = gtk_spin_button_get_value(gProhBall); // Переменная для вывода значения проходного балла как REAL
   /* char prh [50];
    snprintf(prh, sizeof prh, "%.2f", proh_ball_data2); // Вывод значения REAL в строку*/

    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Студент SET ");
    lenstr+=sprintf(str+lenstr, "[Номер зачетной книжки] = %d, ФИО='%s'", zachetka_data, fio_data);
    lenstr+=sprintf(str+lenstr, ", [Дата рождения] = '%s', [Адрес] = '%s', [Проходной балл] = %.2f", CurDate, adres_data, proh_ball_data2);
    lenstr+=sprintf(str+lenstr, " WHERE [Код студента]=%d", CurStrGroup);
    ///ShowSQL(); // Тестовый вывод запроса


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

// Добавить записи в таблицу Успеваемость о новом студенте, если группа уже добавлена
int AddUspStudent()
{

       // Вставка новых записей в таблицу Успеваемость
    char* SQL="INSERT INTO Успеваемость([Код изучения],[Код студента]) \
                SELECT [Код изучения],[Код студента] \
                FROM Студент JOIN Изучение ON Студент.[Код группы] = Изучение.[Код группы] \
                WHERE [Группа добавлена]=1 AND Студент.[Студент добавлен]=0 AND Студент.[Код студента]=";

    sprintf(str, "%s%d", SQL, CurStrGroup);
 ///  ShowSQL(); // Тестовый вывод запроса


    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_free(err);
        return 1;
    }

        // Обновление в таблице Студент поля [Студент добавлен]
    char* SQL2="UPDATE Студент SET [Студент добавлен]=1 \
                WHERE Студент.[Код студента]=";

    sprintf(str, "%s%d", SQL2, CurStrGroup);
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


// Вывод карточки студента на печать

static void DrawPageStudent(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    int zachetka_data = gtk_spin_button_get_value_as_int (gZachetka);
    int day_data=gtk_spin_button_get_value_as_int (gDay);
    int month_data=gtk_spin_button_get_value_as_int (gMonth);
    int year_data=gtk_spin_button_get_value_as_int (gYear);

    sprintf(CurDate,"%02d-%02d-%4d", day_data, month_data, year_data);

    strcpy(fio_data, gtk_entry_get_text(GTK_ENTRY(gFIO)));
    strcpy(adres_data, gtk_entry_get_text(GTK_ENTRY(gAdress)));
    double proh_ball_data2 = gtk_spin_button_get_value(gProhBall);


    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Карточка студента");
    cairo_stroke(cr);

    // Выводим поле "Номер зачетной книжки"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Номер зачетной книжки: %d", zachetka_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "ФИО"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 25.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "ФИО: %s", fio_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Дата рождения"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 30.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Дата рождения: %s", CurDate);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Адрес"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 35.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Адрес: %s", adres_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

     // Выводим поле "Проходной балл"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 40.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Проходной балл: %.2f", proh_ball_data2);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

}

// Печать карточки студента
void PrintStudent()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageStudent), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wGroupStroka), NULL);
}


// Начало печати списка  - подсчет страниц
void BeginPrint1(GtkPrintOperation *oper, GtkPrintContext *context)
{
    Pages1=0;


    char* SQL = "SELECT count([Код студента]) FROM Студент WHERE [Код группы]=";

    sprintf(str, "%s%d",SQL, CurGroupStud);
 ///   ShowSQL();


    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return;
    }

    // Цикл по SQL-запросу и запись в буфер таблицы
    rc = sqlite3_step(stmt);
    Pages1 = sqlite3_column_int(stmt, 0)/StrInPage1;
    if (sqlite3_column_int(stmt, 0)%StrInPage1)
    {
        Pages1++;
    }

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);

    gtk_print_operation_set_n_pages(oper, Pages1);

}

// Вывод итогов списка группы на печать

static void DrawPageGroup1(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

     CurS += 10.0; // Переходим на следующую строку

    char* SQL = "SELECT [Код группы], ROUND(Avg(CAST([Проходной балл] AS REAL)),2) FROM Студент WHERE [Код группы] =";
    char* SQL2 = " GROUP BY [Код группы]";


    // Готовим SQL-запрос
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurGroupStud);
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

        // Выводим поле "Средний проходной балл группы"
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 33.0, CurS);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "Средний проходной балл группы: %s", sqlite3_column_text(stmt, C_BALL1));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

    sqlite3_finalize(stmt);
    return 0;
}


// Вывод страницы из списка на печать
int DrawPageGroup(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код группы], ФИО, strftime('%d.%m.%Y', [Дата рождения]), [Проходной балл] FROM Студент WHERE [Код группы] =";

    char* SQL2 = " ORDER BY [Код группы] LIMIT ";

    // Готовим SQL-запрос
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurGroupStud);
    sprintf(str+lenstr, "%s%d OFFSET %d;",SQL2, StrInPage1, page_nr*StrInPage1);

  ///  ShowSQL(); // Тестовый вывод запроса

    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        ShowSQL(); // Тестовый вывод запроса
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выводим номер страницы
    cairo_move_to (cr, 165.0, 10.0);
    cairo_set_font_size (cr, 3.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Страница № %d из %d", ++page_nr, Pages1);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);


       // Выводим заголовок "Список студентов группы"
    cairo_move_to (cr, 70.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Список студентов группы ");
    cairo_stroke(cr);

    // Выводим переменную "Шифр группы"
    cairo_move_to (cr, 136.0, 20.0);
    sprintf(buf, "%3d", CurGroupShifr);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим шапку таблицы
    cairo_set_line_width (cr, 1.0);
    cairo_move_to (cr, 10.0, 30.0);
    cairo_line_to (cr, 250, 30);
    cairo_stroke (cr);
    cairo_move_to (cr, 12.0, 36.0);
    sprintf(buf, "№ п/п     Фамилия И.О.         Дата рождения            Проходной балл");
    cairo_show_text (cr, buf);
    cairo_stroke(cr);
    cairo_move_to (cr, 10.0, 38.0);
    cairo_line_to (cr, 250.0, 38.0);
    cairo_stroke (cr);

    CurS = 45.0;
    int i=1; // счетчик студентов по порядку

    // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Выводим номер студента по порядку
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 15.0, CurS);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%d", i);
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим ФИО студента
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 33.0, CurS);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_FIO_STUD));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Дату рождения
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 85.0, CurS);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_DATA_ROGD));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Проходной балл
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 150.0, CurS);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_BALL));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

         i++; // Наращиваем номер студента по порядку

        CurS += 5.0; // Переходим на следующую строку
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



// Печать списка группы
void PrintGroup()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "begin_print", G_CALLBACK (BeginPrint1), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageGroup), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageGroup1), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wGroupStroka), NULL);
}



// Кнопка Печать
G_MODULE_EXPORT void on_button25_clicked (GtkButton *button, gpointer label)
{
   PrintStudent();
}

// Кнопка Печать списка группы
G_MODULE_EXPORT void on_button54_clicked (GtkButton *button, gpointer label)
{
   PrintGroup();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button55_clicked (GtkButton *button, gpointer label)
{
    SaveGroupStroka(); // Запись значений в БД
    ReloadGroup1(CurStrGroup); // Обновление записи в окне Группа
    ReloadGroup2(CurGroupStud); // Перерасчет и обновление среднего балла группы
    AddUspStudent(); // Добавить в таблицу Успеваемость записи о новом студенте, если группа уже добавлена
    gtk_widget_destroy (wGroupStroka);
}


// Подсчет среднего балла студента
int Proh_Ball_Stud(int stud)
{
   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

     // Подсчитываем проходной балл студента в группе
     char* SQL = "SELECT [Код студента], Avg(Оценка) \
                  FROM Успеваемость \
                  WHERE Оценка > 0 AND [Код студента] =";


        char* SQL2 = " GROUP BY [Код студента]";
        int lenstr=0;
        lenstr = sprintf(str, "%s%d",SQL, stud);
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

     // Сохранение значения проходного балла студента

    proh_ball_st = sqlite3_column_double(stmt, C_PROH_BALL_ST1); // Переменная для вывода значения проходного балла как REAL

    sqlite3_finalize(stmt);
    return 0;
}


// Вывод окна
void ShowStrGroup(int stud)
{
    CurStrGroup = stud;

    bGroupStroka = gtk_builder_new ();
    gtk_builder_add_from_file (bGroupStroka, "main.glade", NULL);
    wGroupStroka = GTK_WIDGET(gtk_builder_get_object(bGroupStroka, "wGroupStroka"));

    gZachetka = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroka, "gZachetka"));

    gDay = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroka, "gDay"));
    gMonth = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroka, "gMonth"));
    gYear = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroka, "gYear"));

    gFIO = GTK_ENTRY(gtk_builder_get_object(bGroupStroka, "gFIO"));
    gAdress = GTK_ENTRY(gtk_builder_get_object(bGroupStroka, "gAdress"));
    gProhBall = GTK_SPIN_BUTTON(gtk_builder_get_object(bGroupStroka, "gProhBall"));

    gtk_window_set_default_size (GTK_WINDOW (wGroupStroka), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wGroupStroka), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bGroupStroka, NULL);

    Proh_Ball_Stud(stud); // Подсчитываем реальный средний балл студента

    LoadStrGroup(stud);

    gtk_widget_show_all(wGroupStroka);
}
