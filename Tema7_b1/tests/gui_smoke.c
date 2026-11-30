/* Headless integration test of the actual GTK outgoing invoice editor.
   The workflow runs this on a disposable copy of b16.db under xvfb-run. */
#define main example_b16_main
#include "../b16/main.c"
#undef main
#include <stdio.h>

static gboolean close_outgoing_dialog(gpointer data) {
    int *opened = (int *)data;
    GList *windows = gtk_window_list_toplevels();
    for (GList *p=windows; p; p=p->next) {
        GtkWidget *widget=(GtkWidget *)p->data;
        if(GTK_IS_DIALOG(widget)) {
            const gchar *title=gtk_window_get_title(GTK_WINDOW(widget));
            if(title && g_strcmp0(title,"Расходная накладная")==0) {
                *opened=1;
                gtk_dialog_response(GTK_DIALOG(widget),GTK_RESPONSE_CLOSE);
                g_list_free(windows);
                return G_SOURCE_REMOVE;
            }
        }
    }
    g_list_free(windows);
    fprintf(stderr,"FAIL: outgoing invoice GTK dialog was not created\n");
    exit(4);
}

int main(int argc,char **argv) {
    gtk_init(&argc,&argv);
    if(sqlite3_open("b16.db",&db)!=SQLITE_OK) {
        fprintf(stderr,"FAIL: SQLite: %s\n",sqlite3_errmsg(db));
        return 2;
    }
    ShowRash();
    if(!wRash) {
        fprintf(stderr,"FAIL: outgoing list window\n");
        return 3;
    }
    sqlite3_stmt *st=NULL;
    int id=0;
    if(sqlite3_prepare_v2(db,
          "SELECT [Код накладной] FROM Накладные WHERE Тип=0 LIMIT 1",
          -1,&st,NULL)==SQLITE_OK && sqlite3_step(st)==SQLITE_ROW) {
        id=sqlite3_column_int(st,0);
    }
    sqlite3_finalize(st);
    if(id==0) {
        char *err=NULL;
        int ok=sqlite3_exec(db,
          "INSERT INTO Накладные(Тип,Дата,Номер,Сумма) "
          "VALUES(0,'2026-11-30',0,0)",NULL,NULL,&err);
        if(ok!=SQLITE_OK) {
            fprintf(stderr,"FAIL: create test outgoing invoice: %s\n",err?err:"unknown");
            sqlite3_free(err);
            return 5;
        }
        id=(int)sqlite3_last_insert_rowid(db);
    }
    int opened=0;
    g_timeout_add(1200,close_outgoing_dialog,&opened);
    OpenRashDocument(id);
    if(!opened) {
        fprintf(stderr,"FAIL: no visible outgoing invoice editor\n");
        return 6;
    }
    puts("PASS: outgoing invoice GTK window created and closed without a crash");
    gtk_widget_destroy(wRash);
    sqlite3_close(db);
    return 0;
}
