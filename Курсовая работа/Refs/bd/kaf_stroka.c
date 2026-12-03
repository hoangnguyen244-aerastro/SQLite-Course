/*******************************
Ввод строки кафедры (преподаватель)
*********************************/
#include "main.h"

int CurStrKaf;

double CurStroka; // Номер строки для вывода на печать строки с преподавателем

char CurFoto2[256];

char fio_data[1000];
char name_stepen[1000];
char name_zvanie[1000];

int CurKafPrepod;  // Сохранение значения кода кафедры текущего преподавателя для вывода на печать списка преподавателей

char stroka_data[1000];
int id_kaf_data;
int kaf_data;
char Stepen[1000];
char Zvanie[1000];

GtkSpinButton   *gTABN;
GtkWidget       *gFIO_Prepod;
GtkComboBoxText *gStepen;
GtkComboBoxText *gZvanie;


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

// Обозначения полей таблицы "Степень"
enum
{
    C_ID_STEP, C_STEPEN1
};

// Обозначения полей таблицы "Звание"
enum
{
    C_ID_ZVAN, C_ZVANIE1
};

// Загрузка строки кафедры (преподаватель)
int LoadStrKaf(int StrKaf)
{

      char* SQL = "SELECT [Код преподавателя], [Табельный номер], ФИО, Степень, \
                Звание, [Код кафедры]FROM Преподаватель WHERE [Код преподавателя]=";

    // Готовим SQL-запрос
    sprintf(str, "%s%d;",SQL, StrKaf);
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
     gtk_spin_button_set_value(gTABN,sqlite3_column_int(stmt, C_TABN));

    // Сохранение значения кода кафедры текущего преподавателя для вывода на печать списка преподавателей
     CurKafPrepod = sqlite3_column_int(stmt, C_ID_KAF_PREPOD);


    // Вывод ФИО
    if (sqlite3_column_text(stmt, C_FIO_PREPOD)>0)
    {
        sprintf(str, "%s",sqlite3_column_text(stmt, C_FIO_PREPOD));
    }
    else
    {
        sprintf(str, " ");
    }
    gtk_entry_set_text(GTK_ENTRY(gFIO_Prepod),str);


     // Получение степени преподавателя
    if (sqlite3_column_text(stmt, C_STEPEN)>0)
    {

        sprintf(Stepen, "%s",sqlite3_column_text(stmt, C_STEPEN));
    }
    else
    {
        sprintf(Stepen, "(без степени)");
    }


    // Установка текущего значения степени в поле со списком
    for(int i=0;i<11;i++)
    {
        gtk_combo_box_set_active(gStepen, i);
        if(strcmp(Stepen,gtk_combo_box_text_get_active_text(gStepen))==0)
        {
            break;
        }
    }


     // Получение звания преподавателя
    if (sqlite3_column_text(stmt, C_ZVANIE)>0)
    {
       sprintf(Zvanie, "%s",sqlite3_column_text(stmt, C_ZVANIE));
    }
    else
    {
        sprintf(Zvanie, "(не указано)");
    }


     // Установка текущего значения звания в поле со списком
    for(int i=0;i<5;i++)
    {
        gtk_combo_box_set_active(gZvanie, i);
        if(strcmp(Zvanie,gtk_combo_box_text_get_active_text(gZvanie))==0)
        {
            break;
        }
    }

    sqlite3_finalize(stmt);

    return 0;
}



// Сохранение записи
void SaveKafStroka()
{

    int tabn_data = gtk_spin_button_get_value_as_int (gTABN);

    strcpy(fio_data, gtk_entry_get_text(GTK_ENTRY(gFIO_Prepod)));
    strcpy(name_stepen,gtk_combo_box_text_get_active_text(gStepen));
    strcpy(name_zvanie,gtk_combo_box_text_get_active_text(gZvanie));

    // Готовим SQL-запрос
    lenstr = 0;
    lenstr+=sprintf(str, "UPDATE Преподаватель SET ");
    lenstr+=sprintf(str+lenstr, "[Табельный номер] = %d, ФИО='%s'", tabn_data, fio_data);
    lenstr+=sprintf(str+lenstr, ", Степень = '%s', Звание = '%s'", name_stepen, name_zvanie);
    lenstr+=sprintf(str+lenstr, " WHERE [Код преподавателя]=%d", CurStrKaf);
   /// ShowSQL(); // Тестовый вывод запроса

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

// Вывод карточки преподавателя на печать

static void DrawPagePrepod(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    int tabn_data = gtk_spin_button_get_value_as_int (gTABN);
    strcpy(fio_data, gtk_entry_get_text(GTK_ENTRY(gFIO_Prepod)));
    strcpy(name_stepen,gtk_combo_box_text_get_active_text(gStepen));
    strcpy(name_zvanie,gtk_combo_box_text_get_active_text(gZvanie));


    // Выводим заголовок
    cairo_move_to (cr, 80.0, 10.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_show_text (cr, "Карточка преподавателя");
    cairo_stroke(cr);

    // Выводим поле "Табельный номер"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Табельный номер: %d", tabn_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "ФИО"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 25.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "ФИО: %s", fio_data);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Степень"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 30.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Степень: %s", name_stepen);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле "Звание"
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_move_to (cr, 10.0, 35.0);
    cairo_set_font_size (cr, 5.0);
    sprintf(buf, "Звание: %s", name_zvanie);
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

}


// Вывод на печать кафедры
int DrawPageKafPrepod(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код кафедры], [Шифр кафедры], [Наименование кафедры], Телефон, Заведующий, [Фото заведующего] FROM Кафедра WHERE [Код кафедры] =";


    // Готовим SQL-запрос
    sprintf(str, "%s%d",SQL, CurKafPrepod);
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

   // Выводим заголовок "Список преподавателей кафедры"
    cairo_move_to (cr, 50.0, 20.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    sprintf(buf, "Список преподавателей кафедры: %d", sqlite3_column_int(stmt, C_SHIFR_KAF));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);


    // Выводим поле Название кафедры
    cairo_move_to (cr, 10.0, 30.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Название кафедры: %s", sqlite3_column_text(stmt, C_KAF));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле Телефон
    cairo_move_to (cr, 10.0, 35.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Телефон: %s", sqlite3_column_text(stmt, C_TEL));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);

    // Выводим поле Заведующий
    cairo_move_to (cr, 10.0, 40.0);
    cairo_set_font_size (cr, 5.0);
    cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    sprintf(buf, "Заведующий: %s", sqlite3_column_text(stmt, C_ZAV));
    cairo_show_text (cr, buf);
    cairo_stroke(cr);


    if (sqlite3_column_text(stmt, C_ZAV_FOTO) > 0)
    {
        sprintf(CurFoto2,"%s", sqlite3_column_text(stmt, C_ZAV_FOTO));
    }
    else
    {
        strcpy(CurFoto2,"");
    }

    // Выводим поле "Фото"
    GdkPixbuf* pixbuf = gdk_pixbuf_new_from_file(CurFoto2, NULL);
    // Масштабируем фото
    cairo_save(cr);                 // сохраняем контекст рисования
    cairo_scale (cr, 0.15, 0.15);     // масштабируем контекст рисования
    gdk_cairo_set_source_pixbuf(cr, pixbuf, 900, 160);
    cairo_paint (cr);               // выводим изображение
    cairo_restore(cr);              // восстанавливаем контекст рисования

    g_object_unref (pixbuf);


    sqlite3_finalize(stmt);
    return 0;
}


// Вывод страницы из списка на печать
int DrawPageKafPrepod1(GtkPrintOperation *op, GtkPrintContext *context, int page_nr)
{
    cairo_t *cr;
    gchar buf[1000];
    cr = gtk_print_context_get_cairo_context (context);

    char* SQL = "SELECT [Код преподавателя], [Табельный номер], ФИО, Степень, Звание FROM Преподаватель WHERE [Код кафедры] = ";


    // Готовим SQL-запрос
    sprintf(str, "%s%d",SQL, CurKafPrepod);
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
    cairo_move_to (cr, 10.0, 60.0);
    cairo_line_to (cr, 250, 60);
    cairo_stroke (cr);
    cairo_move_to (cr, 12.0, 66.0);
    sprintf(buf, "№ п/п     Таб. номер         Фамилия И.О.           Степень           Звание (должность)");
    cairo_show_text (cr, buf);
    cairo_stroke(cr);
    cairo_move_to (cr, 10.0, 68.0);
    cairo_line_to (cr, 250.0, 68.0);
    cairo_stroke (cr);

    CurStroka = 75.0; // Номер строки для вывода на печать строки с преподавателем
    int i=1; // счетчик преподавателей по порядку

    // Цикл по SQL-запросу и печать строк
    while((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // Выводим номер преподавателя по порядку
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 15.0, CurStroka);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%d", i);
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Табельный номер
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 40.0, CurStroka);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_TABN));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим ФИО преподавателя
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 71.0, CurStroka);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_FIO_PREPOD));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Степень
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 120.0, CurStroka);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_STEPEN));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

        // Выводим Звание
        cairo_select_font_face(cr, "sans serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
        cairo_move_to (cr, 160.0, CurStroka);
        cairo_set_font_size (cr, 5.0);
        sprintf(buf, "%s", sqlite3_column_text(stmt, C_ZVANIE));
        cairo_show_text (cr, buf);
        cairo_stroke(cr);

         i++; // Наращиваем номер преподавателя по порядку

        CurStroka += 5.0; // Переходим на следующую строку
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



// Печать списка преподавателей
void PrintKafPrepod()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageKafPrepod), NULL);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPageKafPrepod1), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wKafStroka), NULL);

}


// Печать карточки преподавателя
void PrintPrepod()
{
    GtkPrintOperation *op;

    op = gtk_print_operation_new ();

    gtk_print_operation_set_n_pages (op, 1);
    gtk_print_operation_set_unit (op, GTK_UNIT_MM);
    g_signal_connect (op, "draw_page", G_CALLBACK (DrawPagePrepod), NULL);
    gtk_print_operation_run (op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW (wKafStroka), NULL);
}

// Кнопка Печать
G_MODULE_EXPORT void on_button31_clicked (GtkButton *button, gpointer label)
{
   PrintPrepod();
}

// Кнопка Печать списка группы
G_MODULE_EXPORT void on_button56_clicked (GtkButton *button, gpointer label)
{
  PrintKafPrepod();
}


// Кнопка Закрыть
G_MODULE_EXPORT void on_button57_clicked (GtkButton *button, gpointer label)
{
    SaveKafStroka(); // Запись значений в БД
    ReloadKaf1(CurStrKaf); // Обновление записи в окне Кафедра
    gtk_widget_destroy (wKafStroka);
}


// Вывод окна
void ShowStrKaf(int prepod)
{
    CurStrKaf = prepod;

    bKafStroka = gtk_builder_new ();
    gtk_builder_add_from_file (bKafStroka, "main.glade", NULL);
    wKafStroka = GTK_WIDGET(gtk_builder_get_object(bKafStroka, "wKafStroka"));

    gTABN = GTK_SPIN_BUTTON(gtk_builder_get_object(bKafStroka, "gTABN"));
    gFIO_Prepod = GTK_ENTRY(gtk_builder_get_object(bKafStroka, "gFIO_Prepod"));

    gStepen = GTK_COMBO_BOX_TEXT(gtk_builder_get_object(bKafStroka, "gStepen"));
    gZvanie = GTK_COMBO_BOX_TEXT(gtk_builder_get_object(bKafStroka, "gZvanie"));

    gtk_window_set_default_size (GTK_WINDOW (wKafStroka), 700, 300);
    gtk_window_set_position(GTK_WINDOW(wKafStroka), GTK_WIN_POS_CENTER);

    gtk_builder_connect_signals (bKafStroka, NULL);

    LoadStrKaf(prepod);

    gtk_widget_show_all(wKafStroka);
}
