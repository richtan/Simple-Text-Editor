#ifndef EDITOR_HPP
#define EDITOR_HPP

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_File_Chooser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Menu_Item.H>
#include <FL/Fl_Return_Button.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Editor.H>
#include <FL/fl_ask.H>

// Global variables
extern int changed;
extern char filename[256];
extern Fl_Text_Buffer *textbuf;
extern int loading;
extern char title[256];
extern Fl_Text_Buffer *stylebuf;

// EditorWindow class declaration
class EditorWindow : public Fl_Double_Window {
public:
  EditorWindow(int w, int h, const char *t);
  ~EditorWindow();

  Fl_Window *replace_dlg;
  Fl_Input *replace_find;
  Fl_Input *replace_with;
  Fl_Button *replace_all;
  Fl_Return_Button *replace_next;
  Fl_Button *replace_cancel;

  Fl_Text_Editor *editor;
  char search[256];
};

// Callback functions
void changed_cb(int, int nInserted, int nDeleted, int, const char *, void *v);
void copy_cb(Fl_Widget *, void *v);
void cut_cb(Fl_Widget *, void *v);
void delete_cb(Fl_Widget *, void *v);
void find_cb(Fl_Widget *w, void *v);
void find2_cb(Fl_Widget *w, void *v);
void new_cb(Fl_Widget *, void *);
void open_cb(Fl_Widget *, void *);
void paste_cb(Fl_Widget *, void *v);
void quit_cb(Fl_Widget *, void *);
void replace_cb(Fl_Widget *, void *v);
void replace2_cb(Fl_Widget *, void *v);
void replall_cb(Fl_Widget *, void *v);
void replcan_cb(Fl_Widget *, void *v);
void saveas_cb(void);
void save_cb(void);
void undo_cb(Fl_Widget *, void *v);
void insert_cb(Fl_Widget *, void *v);
void view_cb(Fl_Widget *, void *v);
void close_cb(Fl_Widget *, void *v);

// Utility functions
int check_save(void);
void load_file(char *newfile, int ipos);
void save_file(char *newfile);
void set_title(Fl_Window *w);

// Style functions
void style_update(int, int, int, int, const char *, void *);
void style_parse(const char *, char *, int);

// Menu items
extern Fl_Menu_Item menuitems[];

#endif // EDITOR_HPP
