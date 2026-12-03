/***************************
Ввод предмета
****************************/
#include "main.h"

int CurPredmet;
int CurTPredmetPrint;
int CurOtdel;
int StrInPage = 50;  // Предметов на странице
int Pages=0;        // Число страниц
char CurFoto[256];
char CurDate[256];

char predmet_data[1000];
int chaci_data;
int lek_data;
int prak_data;
int cem_data;

GtkWidget    *gPredmet;
GtkSpinButton *gChaci;
GtkSpinButton    *gLek;
GtkSpinButton    *gPrak;
GtkSpinButton    *gCem;


// Поля таблицы Предмет
enum
{
    C_ID, C_NAME, C_CHACI, C_LEK, C_PRAK, C_CEM
};


// Вывод карточки предмета на печать

static void DrawPagePredmet(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    strcpy(predmet_data, gtk_entry_get_text(GTK_ENTRY(gPredmet)));
    chaci_data = gtk_spin_button_get_value_as_int (gChaci);
    lek_data = gtk_spin_button_get_value_as_int (gLek);
    prak_data = gtk_spin_button_get_value_as_int (gPrak);
    cem_data = gtk_spin_button_get_value_as_int (gCem);

    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Карточка предмета");
    cairo_stroke(cr);

    // Выводим поле "Предмет"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Предмет - %s", predmet_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Часы"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 25.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Часы - %d", chaci_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Лекции"
    cairo_move_to (cr, 10.0, 30.0);
    sprintf(buf, "Лекции - %d", lek_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Практика"
    cairo_move_to (cr, 10.0, 35.0);
    sprintf(buf, "Практика - %d", prak_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Семестров"
    cairo_move_to (cr, 10.0, 40.0);
    sprintf(buf, "Семестров - %d", cem_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

}

// Печать карточки предмета
void PrintPredmet()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePredmet), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wPredmet), NULL);
}

// Вывод страницы из списка на печать
int DrawPagePredmeti(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];

    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код предмета], [Наименование предмета], [Всего часов], [Часы лекций], [Часы практики], [Число семестров]\
        FROM Предмет LIMIT ";


    // Готовим SQL-запрос
    sprintf(str, "%s%d OFFSET %d;",SQL, StrInPage, page_nr*StrInPage);
   ///ShowSQL(); // Тестовый вывод запроса
    // Готовим SQL-запрос к БД
    if(sqlite3_prepare_v2(db, str, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 3;
    }

    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    sprintf(buf, "Страница № %d из %d", ++page_nr, Pages);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим шапку таблицы
    cairo_set_line_width (cr, 1.0);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_line_to (cr, 250, 20);
    cairo_stroke (cr);
    cairo_move_to (cr, 12.0, 26.0);
    sprintf(buf, "Предмет                       Всего часов            Часы лекций         Часы практики        Число семестров");
    cairo_show_text (cr, buf);
    cairo_stroke(cr);
    cairo_move_to (cr, 10.0, 28.0);
    cairo_line_to (cr, 250.0, 28.0);
    cairo_stroke (cr);

    double CurStr = 35.0;
    // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Выводим поле "Предмет"
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 10.0, CurStr);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_NAME));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим поле "Всего часов"
        cairo_move_to (cr, 75.0, CurStr);
        sprintf(buf, "%3d", sqlite3_column_int(stmt, C_CHACI));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

          // Выводим поле "Часы лекций"
        cairo_move_to (cr, 125.0, CurStr);
        sprintf(buf, "%3d", sqlite3_column_int(stmt, C_LEK));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим поле "Часы практики"
        cairo_move_to (cr, 170.0, CurStr);
        sprintf(buf, "%3d", sqlite3_column_int(stmt, C_PRAK));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим поле "Число семестров"
        cairo_move_to (cr, 225.0, CurStr);
        sprintf(buf, "%3d", sqlite3_column_int(stmt, C_CEM));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        CurStr += 5.0; // Переходим на следующую строку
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


// Начало печати списка  - подсчет страниц
void BeginPrint(GtkPrintOperation *oper, GtkPrintContext *context)
{
    Pages=0;


    char* SQL = "SELECT count([Наименование предмета]) FROM Предмет";


    if(sqlite3_prepare_v2(db, SQL, -1, &stmt, NULL) != SQLITE_OK)
    {
        sprintf(str, "Ошибка подготовки SQL-запроса: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return;
    }

    // Цикл по SQL-запросу и запись в буфер таблицы
    rc = sqlite3_step(stmt);
    Pages = sqlite3_column_int(stmt, 0)/StrInPage;
    if (sqlite3_column_int(stmt, 0)%StrInPage)
    {
        Pages++;
    }

    // Освобождаем строку запроса
    sqlite3_finalize(stmt);

    gtk_print_operation_set_n_pages(oper, Pages);
}

// Печать списка предметов
void PrintPredmeti()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "begin_print", G_CALLBACK (BeginPrint), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePredmeti), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wPredmet), NULL);
}

// Загрузка записи
int LoadRecord(int predmet)
{

    char* SQL = "SELECT [Код предмета], [Наименование предмета], [Всего часов], \
                [Часы лекций], [Часы практики], [Число семестров]  \
                FROM Предмет  WHERE [Код предмета]=";


    // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, predmet);
 ///   ShowSQL(); // Тестовый вывод запроса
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
    if (sqlite3_column_text(stmt, C_NAME)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_NAME));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gPredmet),str);

    gtk_spin_button_set_value(gChaci,sqlite3_column_int(stmt, C_CHACI));
    gtk_spin_button_set_value(gLek,sqlite3_column_int(stmt, C_LEK));
    gtk_spin_button_set_value(gPrak,sqlite3_column_int(stmt, C_PRAK));
    gtk_spin_button_set_value(gCem,sqlite3_column_int(stmt, C_CEM));

     sqlite3_finalize(stmt);
    return 0;
}


// Сохранение записи
void SaveRecord()
{
    strcpy(predmet_data, gtk_entry_get_text(GTK_ENTRY(gPredmet)));
    chaci_data = gtk_spin_button_get_value_as_int (gChaci);
    lek_data = gtk_spin_button_get_value_as_int (gLek);
    prak_data = gtk_spin_button_get_value_as_int (gPrak);
    cem_data = gtk_spin_button_get_value_as_int (gCem);

     // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Предмет SET [Наименование предмета]=");
    lenstr+=sprintf(str+lenstr, "'%s', [Всего часов]=%d", predmet_data, chaci_data);
    lenstr+=sprintf(str+lenstr, ", [Часы лекций] = %d,[Часы практики] = %d", lek_data, prak_data);
    lenstr+=sprintf(str+lenstr, ", [Число семестров] = %d", cem_data);
    lenstr+=sprintf(str+lenstr, " WHERE [Код предмета]=%d", CurPredmet);
     /// ShowSQL(); // Тестовый вывод запроса

    // Записываем в БД
    if (sqlite3_exec(db, str, 0, 0, &err))
    {
        sprintf(str, "Ошибка выполнения SQL-запроса: %sn", err);
        sqlite3_free(err);
        return;
    }
}

// Кнопка Закрыть
G_MODULE_EXPORT void on_button12_clicked (GtkButton *button, gpointer label)
{
    SaveRecord(); // Запись значений в БД
    Reload(CurPredmet); // Обновление записи в окне Сотрудники
    gtk_widget_destroy (wPredmet);
}

// Кнопка Печать
G_MODULE_EXPORT void on_button14_clicked (GtkButton *button, gpointer label)
{
   PrintPredmet();
}

// Кнопка Печать списка
G_MODULE_EXPORT void on_button15_clicked (GtkButton *button, gpointer label)
{
   PrintPredmeti();
}


// Вывод окна
void ShowPredmet(int predmet)
{
    CurPredmet = predmet;

    bPredmet = gtk_builder_new ();
    gtk_builder_add_from_file (bPredmet, "main.glade", NULL);
    wPredmet = GTK_WIDGET(gtk_builder_get_object(bPredmet, "wPredmet"));
    gPredmet = GTK_WIDGET(gtk_builder_get_object(bPredmet, "entry1"));
    gChaci = GTK_SPIN_BUTTON(gtk_builder_get_object(bPredmet, "spinbutton1"));
    gLek = GTK_SPIN_BUTTON(gtk_builder_get_object(bPredmet, "spinbutton4"));
    gPrak = GTK_SPIN_BUTTON(gtk_builder_get_object(bPredmet, "spinbutton5"));
    gCem = GTK_SPIN_BUTTON(gtk_builder_get_object(bPredmet, "spinbutton6"));

    gtk_window_set_default_size (GTK_WINDOW (wPredmet), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wPredmet), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bPredmet, NULL);

    LoadRecord(predmet);

    gtk_widget_show_all(wPredmet);
}
