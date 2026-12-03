#ifndef MAIN_H_INCLUDED
#define MAIN_H_INCLUDED

#include <stdlib.h>
#include <gtk/gtk.h>
#include <sqlite3.h>
#include <string.h>
#include <math.h>
#include "predmet.h"
#include "predmeti.h"
#include "group.h"
#include "group_stroki.h"
#include "group_stroka.h"
#include "kaf.h"
#include "kaf_stroki.h"
#include "kaf_stroka.h"
#include "plan.h"
#include "plan_stroki.h"
#include "plan_stroka.h"
#include "usp.h"
#include "usp_stroki.h"
#include "usp_stroka.h"
#include <locale.h> // Для изменение десятичного разделителя на точку

// Структуры данных для базы данных
sqlite3 *db;    // хэндл БД
sqlite3_stmt* stmt; // строка запроса к БД
char *err;
int rc;

// Структуры данных для окон
GtkWidget   *wMain, *wPredmeti, *wPredmet, *wGroup, *wGroupStroki, *wGroupStroka, *wKaf, *wKafStroki, *wKafStroka, *wPlan, *wPlanStroki, *wPlanStroka, *wUsp, *wUspStroki, *wUspStroka;
GtkBuilder  *builder1, *builder2, *bPredmet, *builder_group, *bGroupStroki, *bGroupStroka, *builder_kaf, *bKafStroki, *bKafStroka, *bPlan, *bPlanStroki, *bPlanStroka, *bUsp, *bUspStroki, *bUspStroka;

char str[1000];
char str1[1000];
char str2[1000];
int lenstr;

void StartDB();
void EndDB();
void ShowError();
int ShowSQL();

#endif // MAIN_H_INCLUDED
