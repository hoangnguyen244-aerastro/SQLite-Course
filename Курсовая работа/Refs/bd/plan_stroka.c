/*******************************
Ввод строки плана для группы
*********************************/
#include "main.h"

int CurStrPlan;
int CurPredmet;
int CurPrepod;

int CurGroupPlan;  // Сохранение значения кода группы текущей строки таблицы Изучение для вывода на печать списка плана занятий

double CurStroka1; // Номер строки для вывода на печать списка плана занятий группы в текущем семестре
double proh_ball_pred; // Для сохранения среднего балла группы по предмету перед обновлением в таблице Изучение

 // Задание переменных для полей ввода со списком
 int j=0;
 int k=0;
 int CurStr=0;
 int CurStr1=0;

// Задание размера массива
    #define LEN 1000

// Задание массивов из целых чисел для списков с кодами предметов и преподавателей
    int NomPred[LEN];
    int NomPrep[LEN];

char VidZan[1000];

char stroka_data[1000];
int id_plan_data;
int plan_data;

GtkComboBoxText *gPredmet;
GtkComboBoxText *gPrepod;
GtkComboBoxText *gVidZan;
GtkSpinButton   *gChaci;
GtkSpinButton   *gSr_Ball_Gr;


// Обозначения полей таблицы "Изучение"
enum
{
    C_ID_IZUCH, C_ID_GROUP_IZUCH, C_PREDMET, C_PREPOD, C_VID_ZAN, C_CHACI_IZUCH, C_SR_BALL_GR
};


// Обозначения полей таблицы "Группа"
enum
{
    C_ID_GROUP, C_SHIFR_GR, C_KOL_ST, C_PROH_BALL
};


// Поля таблицы Предмет
enum
{
    C_ID, C_NAME, C_CHACI, C_LEK, C_PRAK, C_CEM
};


// Обозначения полей таблицы "Преподаватель"
enum
{
    C_ID_PREPOD, C_FIO_PREPOD, C_STEPEN, C_ZVANIE, C_ID_KAF_PREPOD
};

// Обозначения полей вывода на печать итогов списка плана занятий для группы
enum
{
    C_GROUP1, C_SUM_CHACI
};

// Поля для запроса подсчета среднего балла группы по предмету
enum
{
    C_ID_GROUP1, C_PROH_BALL1
};

// Загрузка строки плана
int LoadStrPlan(int StrPlan)
{

     char* SQL = "SELECT [Код изучения], [Код группы], [Код предмета], [Код преподавателя], \
                [Вид занятий], Часы, [Средний балл группы] \
                FROM Изучение  WHERE [Код изучения]=";


    // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, StrPlan);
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


    // Сохранение текущих кодов предмета и преподавателя для загрузки списков
    CurPredmet = sqlite3_column_int(stmt, C_PREDMET);
    CurPrepod = sqlite3_column_int(stmt, C_PREPOD);

    // Сохранение значения кода группы текущей строки таблицы Изучение для вывода на печать списка плана занятий
    CurGroupPlan = sqlite3_column_int(stmt, C_ID_GROUP_IZUCH);

    gtk_spin_button_set_value(gSr_Ball_Gr,sqlite3_column_double(stmt, C_SR_BALL_GR)); // Вывод Среднего балла группы

     // Получение вида занятий
    if (sqlite3_column_text(stmt, C_VID_ZAN)>0)
    {

        sprintf(VidZan, "%s",sqlite3_column_text(stmt, C_VID_ZAN));
    }
    else
    {
        sprintf(VidZan, "(вид занятий не указан)");
    }


    // Установка текущего значения вида занятий в поле со списком
    for(int i=0;i<4;i++)
    {
        gtk_combo_box_set_active(gVidZan, i);
        if(strcmp(VidZan,gtk_combo_box_text_get_active_text(gVidZan))==0)
        {
            break;
        }
    }


    // Запись в виджеты часов на предмет
     gtk_spin_button_set_value(gChaci,sqlite3_column_int(stmt, C_CHACI_IZUCH));


    sqlite3_finalize(stmt);
    return 0;
}

// Заполнение списка предметов
int LoadCombobox1()
{

    int i=0;
    char* SQL = "SELECT [Код предмета], [Наименование предмета] FROM Предмет";


    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }


    // Цикл по SQL-запросу и запись в буфер таблицы
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        NomPred[i] = sqlite3_column_int(stmt, C_ID);
        i++;
        CurStr1 = sqlite3_column_int(stmt, C_ID);
        gtk_combo_box_text_insert_text (gPredmet, CurStr1, (char*) sqlite3_column_text(stmt, C_NAME));
    }
    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 4;
    }

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);

      // Находим текущее значение кода преподавателя в массиве NomPred
    for(k=0;k<CurStr1;k++)
    {
         if(NomPred[k]==CurPredmet)
        {
            break;
        }
    }

    // Устанавливаем активный элемент
    if (CurPredmet > 0)
    {
         gtk_combo_box_set_active(gPredmet,k);
    }
    return 0;
}


// Заполнение списка преподавателей
int LoadCombobox2()
{
    int i=0;

    char* SQL = "SELECT [Код преподавателя], ФИО FROM Преподаватель";

    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Цикл по SQL-запросу и запись в буфер таблицы (заполнение списка преподавателей) и заполнение массива с текущими кодами преподвателей
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        NomPrep[i] = sqlite3_column_int(stmt, C_ID_PREPOD);
        i++;
        CurStr = sqlite3_column_int(stmt, C_ID_PREPOD);
        gtk_combo_box_text_insert_text (gPrepod, CurStr, (char*) sqlite3_column_text(stmt, C_FIO_PREPOD));
    }
    if(rc != SQLITE_DONE)
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 4;
    }


    // Освобождаем строку запроса
    sqlite3_finalize(stmt);

      // Находим текущее значение кода преподавателя в массиве NomPrep
    for(j=0;j<CurStr;j++)
    {
         if(NomPrep[j]==CurPrepod)
        {
            break;
        }
    }

    // Устанавливаем активный элемент
    if (CurPrepod > 0)
    {
         gtk_combo_box_set_active(gPrepod,j);
    }
    return 0;
}


// Сохранение записи
void SavePlanStroka()
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    int predmet_data;
    int prepod_data;
    char name_vid_zan[1000];

    double sr_ball_data = gtk_spin_button_get_value(gSr_Ball_Gr); // Переменная для вывода значения проходного балла как REAL

    // Находим текущее значение кода преподавателя в массиве NomPrep
    prepod_data = gtk_combo_box_get_active(GTK_COMBO_BOX(gPrepod));

    for(j=0;j<CurStr;j++)
    {
         if(j==prepod_data)
        {
            break;
        }
    }
    prepod_data = NomPrep[j];

    // Находим текущее значение кода предмета в массиве NomPred
    predmet_data = gtk_combo_box_get_active(GTK_COMBO_BOX(gPredmet));

    for(k=0;k<CurStr1;k++)
    {
         if(k==predmet_data)
        {
            break;
        }
    }
    predmet_data = NomPred[k];

    strcpy(name_vid_zan,gtk_combo_box_text_get_active_text(gVidZan));

    int kol_data = gtk_spin_button_get_value_as_int (gChaci);


    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Изучение SET ");
    lenstr+=sprintf(str+lenstr, "[Код предмета] = %d, [Код преподавателя] = %d", predmet_data, prepod_data);
    lenstr+=sprintf(str+lenstr, ", [Вид занятий] = '%s', Часы = %d, [Средний балл группы] = %.2f", name_vid_zan, kol_data, sr_ball_data);
    lenstr+=sprintf(str+lenstr, " WHERE [Код изучения]=%d", CurStrPlan);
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

// Вывод карточки плана на печать

static void DrawPagePlanStr(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    char predmet_data[1000];
    char prepod_data[1000];
    char name_vid_zan[1000];

    strcpy(predmet_data,gtk_combo_box_text_get_active_text(gPredmet));
    strcpy(prepod_data,gtk_combo_box_text_get_active_text(gPrepod));
    strcpy(name_vid_zan,gtk_combo_box_text_get_active_text(gVidZan));

    int kol_data = gtk_spin_button_get_value_as_int (gChaci);
    double sr_ball_data = gtk_spin_button_get_value(gSr_Ball_Gr); // Переменная для вывода значения проходного балла как REAL


    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Карточка плана занятий");
    cairo_stroke(cr);

    // Выводим поле "Предмет"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Предмет: %s", predmet_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Преподаватель"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 25.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Преподаватель: %s", prepod_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Вид занятий"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 30.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Вид занятий: %s", name_vid_zan);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Часы"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 35.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Часы: %d", kol_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

     // Выводим поле "Средний балл группы"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 40.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Средний балл группы: %.2f", sr_ball_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

}

// Печать карточки строки плана занятий для группы
void PrintPlanStr()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePlanStr), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wPlanStroka), NULL);
}

// Вывод на печать плана занятий группы
int DrawPagePlanGroup(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код группы], [Шифр группы], [Количество студентов], [Проходной балл] FROM Группа WHERE [Код группы] =";


    // Готовим SQL-запрос
    sprintf(str, "%s%d",SQL, CurGroupPlan);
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

   // Выводим заголовок "План занятий группы:"
    cairo_move_to (cr, 70.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    sprintf(buf, "План занятий группы: %d", sqlite3_column_int(stmt, C_SHIFR_GR));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);


    // Выводим поле Количество студентов
    cairo_move_to (cr, 10.0, 30.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Количество студентов: %d", sqlite3_column_int(stmt, C_KOL_ST));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле Проходной балл
    cairo_move_to (cr, 10.0, 35.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Проходной балл: %.2f", sqlite3_column_double(stmt, C_PROH_BALL));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    sqlite3_finalize(stmt);
    return 0;

}

// Вывод страницы из списка на печать
int DrawPagePlanGroup1(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код изучения], [Код группы], [Наименование предмета], \
                ФИО, [Вид занятий],\
                [Часы], [Средний балл группы]\
                FROM Преподаватель \
                JOIN Предмет ON Предмет.[Код предмета] = iz.[Код предмета] \
                JOIN Изучение AS iz  ON Преподаватель.[Код преподавателя] = iz.[Код преподавателя]\
                WHERE [Код группы]=";

      // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, CurGroupPlan);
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
    cairo_move_to (cr, 10.0, 40.0);
    cairo_line_to (cr, 250, 40);
    cairo_stroke (cr);
    cairo_move_to (cr, 12.0, 46.0);
    sprintf(buf, "№ п/п     Предмет                Преподаватель        Вид занятий       Часы    Ср. балл");
    cairo_show_text (cr, buf);
    cairo_stroke(cr);
    cairo_move_to (cr, 10.0, 48.0);
    cairo_line_to (cr, 250.0, 48.0);
    cairo_stroke (cr);

    CurStroka1 = 55.0; // Номер строки для вывода на печать строки плана занятий
    int i=1; // счетчик строк плана занятий по порядку

    // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Выводим номер строки плана по порядку
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 15.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%d", i);
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Предмет
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 33.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_PREDMET));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);


        // Выводим Преподавателя
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 76.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_PREPOD));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Вид занятий
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 132.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_VID_ZAN));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Часы
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 165.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_CHACI_IZUCH));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Средний балл группы по предмету
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 185.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_SR_BALL_GR));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);


         i++; // Наращиваем номер преподавателя по порядку

        CurStroka1 += 5.0; // Переходим на следующую строку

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


// Вывод итогов плана занятий на печать

static void DrawPagePlanGroup2(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    CurStroka1 += 10.0; // Переходим на следующую строку

    char* SQL = "SELECT [Код группы], Sum(Часы) FROM Изучение WHERE [Код группы] =";
    char* SQL2 = " GROUP BY [Код группы]";

    // Готовим SQL-запрос
    int lenstr=0;
    lenstr = sprintf(str, "%s%d",SQL, CurGroupPlan);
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

        // Выводим поле "Итого часов в текущем семестре"
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 10.0, CurStroka1);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "Итого часов в текущем семестре: %s", sqlite3_column_text(stmt, C_SUM_CHACI));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

    sqlite3_finalize(stmt);
    return 0;
}

// Печать списка группы
void PrintPlanGroup()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePlanGroup), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePlanGroup1), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePlanGroup2), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wPlanStroka), NULL);

}

// Кнопка Печать строки плана занятий для группы в текущем семестре
G_MODULE_EXPORT void on_button40_clicked (GtkButton *button, gpointer label)
{
   PrintPlanStr();
}

// Кнопка Печать списка плана занятий для группы в текущем семестре
G_MODULE_EXPORT void on_button58_clicked (GtkButton *button, gpointer label)
{
   PrintPlanGroup();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button59_clicked (GtkButton *button, gpointer label)
{
    SavePlanStroka(); // Запись значений в БД
    ReloadPlan1(CurStrPlan); // Обновление записи в окне Занятия в текущем семестре
    gtk_widget_destroy (wPlanStroka);
}


// Обновление проходного балла группы по предмету в таблице Изучение
int UpdateProh_Ball_Pred(int plan)
{
    setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

    // Обновляем средний балл группы по предмету в таблице Изучение
 char* SQL = "UPDATE Изучение SET [Средний балл группы] = ";

        char* SQL2 = " WHERE [Код изучения] =";
        int lenstr=0;
        lenstr = sprintf(str, "%s%.2f",SQL, proh_ball_pred);
        sprintf(str+lenstr, "%s%d",SQL2, plan);

 /// ShowSQL(); // Тестовый вывод запроса

          // Записываем в БД
        if (sqlite3_exec(db, str, 0, 0, &err))
        {
            sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
            ShowSQL(); // Тестовый вывод запроса
            sqlite3_free(err);
            return;
        }
}


// Подсчет проходного балла группы по предмету в группе
int Proh_Ball_Pred(int plan)
{
   setlocale(LC_NUMERIC, "C"); // Включение разделителя "точка"

     // Подсчитываем средний балл группы по предмету
     char* SQL = "SELECT [Код изучения], Avg(Оценка) \
                  FROM Успеваемость \
                  WHERE [Код изучения] =";

        char* SQL2 = " GROUP BY [Код изучения]";
        int lenstr=0;
        lenstr = sprintf(str, "%s%d",SQL, plan);
        sprintf(str+lenstr, "%s",SQL2);

 ///  ShowSQL(); // Тестовый вывод запроса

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

    proh_ball_pred = sqlite3_column_double(stmt, C_PROH_BALL1); // Переменная для вывода значения проходного балла как REAL

    sqlite3_finalize(stmt);
    return 0;
}



// Вывод окна
void ShowStrPlan(int plan)
{
    CurStrPlan = plan;

    bPlanStroka = gtk_builder_new ();
    gtk_builder_add_from_file (bPlanStroka, "main.glade", NULL);
    wPlanStroka = GTK_WIDGET(gtk_builder_get_object(bPlanStroka, "wPlanStroka"));


    gPredmet = GTK_COMBO_BOX_TEXT(gtk_builder_get_object(bPlanStroka, "gPREDMET"));
    gPrepod = GTK_COMBO_BOX_TEXT(gtk_builder_get_object(bPlanStroka, "gPREPOD"));
    gVidZan = GTK_COMBO_BOX_TEXT(gtk_builder_get_object(bPlanStroka, "gVID_ZAN"));
    gChaci = GTK_SPIN_BUTTON(gtk_builder_get_object(bPlanStroka, "gChaci"));
    gSr_Ball_Gr = GTK_SPIN_BUTTON(gtk_builder_get_object(bPlanStroka, "gSR_BALL_RR"));

    gtk_window_set_default_size (GTK_WINDOW (wPlanStroka), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wPlanStroka), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bPlanStroka, NULL);

    Proh_Ball_Pred(plan); // Подсчитываем средний балл группы
    UpdateProh_Ball_Pred(plan); // Обновляем средний балл группы

    LoadStrPlan(plan);
    LoadCombobox1();
    LoadCombobox2();

    gtk_widget_show_all(wPlanStroka);
}
