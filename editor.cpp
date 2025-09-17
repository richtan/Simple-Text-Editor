#include "editor.hpp"
#include <cerrno>
#include <cstdlib>
#include <cstring>

int changed = 0;
char filename[256] = "";
Fl_Text_Buffer *textbuf;
char title[256] = "";

void changed_cb(int, int nInserted, int nDeleted, int, const char *, void *v) {
  if ((nInserted || nDeleted) && !loading)
    changed = 1;
  EditorWindow *w = (EditorWindow *)v;
  set_title(w);
  if (loading)
    w->editor->show_insert_position();
}

void copy_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  Fl_Text_Editor::kf_copy(0, e->editor);
}

void cut_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  Fl_Text_Editor::kf_cut(0, e->editor);
}

void delete_cb(Fl_Widget *, void *v) { textbuf->remove_selection(); }

void find_cb(Fl_Widget *w, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  const char *val;

  val = fl_input("Search String:", e->search);
  if (val != NULL) {
    // User entered a string - go find it!
    strcpy(e->search, val);
    find2_cb(w, v);
  }
}

void new_cb(Fl_Widget *, void *) {
  if (!check_save())
    return;

  filename[0] = '\0';
  textbuf->select(0, textbuf->length());
  textbuf->remove_selection();
  changed = 0;
  textbuf->call_modify_callbacks();
}

void open_cb(Fl_Widget *, void *) {
  if (!check_save())
    return;

  char *newfile = fl_file_chooser("Open File?", "*", filename);
  if (newfile != NULL)
    load_file(newfile, -1);
}

void paste_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  Fl_Text_Editor::kf_paste(0, e->editor);
}

void quit_cb(Fl_Widget *, void *) {
  if (changed && !check_save())
    return;

  exit(0);
}

void replace_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  e->replace_dlg->show();
}

void replace2_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  const char *find = e->replace_find->value();
  const char *replace = e->replace_with->value();

  if (find[0] == '\0') {
    // Search string is blank; get a new one...
    e->replace_dlg->show();
    return;
  }

  e->replace_dlg->hide();

  int pos = e->editor->insert_position();
  int found = textbuf->search_forward(pos, find, &pos);

  if (found) {
    // Found a match; update the position and replace text...
    textbuf->select(pos, pos + strlen(find));
    textbuf->remove_selection();
    textbuf->insert(pos, replace);
    textbuf->select(pos, pos + strlen(replace));
    e->editor->insert_position(pos + strlen(replace));
    e->editor->show_insert_position();
  } else
    fl_alert("No occurrences of \'%s\' found!", find);
}

void replall_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  const char *find = e->replace_find->value();
  const char *replace = e->replace_with->value();

  find = e->replace_find->value();
  if (find[0] == '\0') {
    // Search string is blank; get a new one...
    e->replace_dlg->show();
    return;
  }

  e->replace_dlg->hide();

  e->editor->insert_position(0);
  int times = 0;

  // Loop through the whole string
  for (int found = 1; found;) {
    int pos = e->editor->insert_position();
    found = textbuf->search_forward(pos, find, &pos);

    if (found) {
      // Found a match; update the position and replace text...
      textbuf->select(pos, pos + strlen(find));
      textbuf->remove_selection();
      textbuf->insert(pos, replace);
      e->editor->insert_position(pos + strlen(replace));
      e->editor->show_insert_position();
      times++;
    }
  }

  if (times)
    fl_message("Replaced %d occurrences.", times);
  else
    fl_alert("No occurrences of \'%s\' found!", find);
}

void replcan_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  e->replace_dlg->hide();
}

void saveas_cb(void) {
  char *newfile;

  newfile = fl_file_chooser("Save File As?", "*", filename);
  if (newfile != NULL)
    save_file(newfile);
}

void save_cb(void) {
  if (filename[0] == '\0') {
    // No filename - get one!
    saveas_cb();
    return;
  } else
    save_file(filename);
}

int check_save(void) {
  if (!changed)
    return 1;

  int r = fl_choice("The current file has not been saved.\n"
                    "Would you like to save it now?",
                    "Cancel", "Save", "Discard");

  if (r == 1) {
    save_cb(); // Save the file...
    return !changed;
  }

  return (r == 2) ? 1 : 0;
}

int loading = 0;
void load_file(char *newfile, int ipos) {
  loading = 1;
  int insert = (ipos != -1);
  changed = insert;
  if (!insert)
    strcpy(filename, "");
  int r;
  if (!insert)
    r = textbuf->loadfile(newfile);
  else
    r = textbuf->insertfile(newfile, ipos);
  if (r)
    fl_alert("Error reading from file \'%s\':\n%s.", newfile, strerror(errno));
  else if (!insert)
    strcpy(filename, newfile);
  loading = 0;
  textbuf->call_modify_callbacks();
}

void save_file(char *newfile) {
  if (textbuf->savefile(newfile))
    fl_alert("Error writing to file \'%s\':\n%s.", newfile, strerror(errno));
  else
    strcpy(filename, newfile);
  changed = 0;
  textbuf->call_modify_callbacks();
}

void set_title(Fl_Window *w) {
  if (filename[0] == '\0')
    strcpy(title, "Simple Text Editor - Untitled");
  else {
    char *slash;
    slash = strrchr(filename, '/');
#ifdef WIN32
    if (slash == NULL)
      slash = strrchr(filename, '\\');
#endif
    if (slash != NULL)
      strcpy(title, slash + 1);
    else
      strcpy(title, filename);
  }

  if (changed)
    strcat(title, " (modified)");

  w->label(title);
}

void undo_cb(Fl_Widget *, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  Fl_Text_Editor::kf_undo(0, e->editor);
}

void find2_cb(Fl_Widget *w, void *v) {
  EditorWindow *e = (EditorWindow *)v;
  if (e->search[0] == '\0') {
    // Search string is blank; get a new one...
    find_cb(w, v);
    return;
  }

  int pos = e->editor->insert_position();
  int found = textbuf->search_forward(pos, e->search, &pos);
  if (found) {
    // Found a match; select and update the position...
    textbuf->select(pos, pos + strlen(e->search));
    e->editor->insert_position(pos + strlen(e->search));
    e->editor->show_insert_position();
  } else
    fl_alert("No occurrences of \'%s\' found!", e->search);
}

void insert_cb(Fl_Widget *, void *v) {
  if (!check_save())
    return;

  char *newfile = fl_file_chooser("Insert File?", "*", filename);
  if (newfile != NULL) {
    // Get the current window to access the editor
    EditorWindow *w = (EditorWindow *)v;
    int pos = w->editor->insert_position();
    load_file(newfile, pos);
  }
}

void view_cb(Fl_Widget *, void *) {
  EditorWindow *w = new EditorWindow(500, 500, "Editor Window");
  w->editor = new Fl_Text_Editor(0, 30, 640, 370);
  w->editor->buffer(textbuf);
  textbuf->add_modify_callback(changed_cb, w);
  textbuf->call_modify_callbacks();
  w->editor->textfont(FL_COURIER);
  w->show();
}

void close_cb(Fl_Widget *, void *v) {
  EditorWindow *w = (EditorWindow *)v;
  w->hide();
}

// EditorWindow constructor
EditorWindow::EditorWindow(int w, int h, const char *t)
    : Fl_Double_Window(w, h, t) {
  // Initialize search string
  search[0] = '\0';

  // Create replace dialog
  replace_dlg = new Fl_Window(300, 105, "Replace");
  replace_find = new Fl_Input(70, 10, 200, 25, "Find:");
  replace_with = new Fl_Input(70, 40, 200, 25, "Replace:");
  replace_all = new Fl_Button(10, 70, 90, 25, "Replace All");
  replace_next = new Fl_Return_Button(105, 70, 120, 25, "Replace Next");
  replace_cancel = new Fl_Button(230, 70, 60, 25, "Cancel");

  // Set callbacks for replace dialog
  replace_all->callback(replall_cb, this);
  replace_next->callback(replace2_cb, this);
  replace_cancel->callback(replcan_cb, this);

  replace_dlg->end();
  replace_dlg->set_non_modal();
}

// EditorWindow destructor
EditorWindow::~EditorWindow() {
  // FLTK will handle cleanup of child widgets
}

Fl_Menu_Item menuitems[] = {
    {"&File", 0, 0, 0, FL_SUBMENU},
    {"&New File", 0, (Fl_Callback *)new_cb},
    {"&Open File...", FL_CTRL + 'o', (Fl_Callback *)open_cb},
    {"&Insert File...", FL_CTRL + 'i', (Fl_Callback *)insert_cb},
    {"&Save File", FL_CTRL + 's', (Fl_Callback *)save_cb},
    {"Save File &As...", FL_CTRL + FL_SHIFT + 's', (Fl_Callback *)saveas_cb, 0,
     FL_MENU_DIVIDER},
    {"New &View", FL_ALT + 'v', (Fl_Callback *)view_cb},
    {"&Close View", FL_CTRL + 'w', (Fl_Callback *)close_cb, 0, FL_MENU_DIVIDER},
    {"E&xit", FL_CTRL + 'q', (Fl_Callback *)quit_cb},
    {0},

    {"&Edit", 0, 0, 0, FL_SUBMENU},
    {"&Undo", FL_CTRL + 'z', (Fl_Callback *)undo_cb, 0, FL_MENU_DIVIDER},
    {"Cu&t", FL_CTRL + 'x', (Fl_Callback *)cut_cb},
    {"&Copy", FL_CTRL + 'c', (Fl_Callback *)copy_cb},
    {"&Paste", FL_CTRL + 'v', (Fl_Callback *)paste_cb},
    {"&Delete", 0, (Fl_Callback *)delete_cb},
    {0},

    {"&Search", 0, 0, 0, FL_SUBMENU},
    {"&Find...", FL_CTRL + 'f', (Fl_Callback *)find_cb},
    {"F&ind Again", FL_CTRL + 'g', (Fl_Callback *)find2_cb},
    {"&Replace...", FL_CTRL + 'r', (Fl_Callback *)replace_cb},
    {"Re&place Again", FL_CTRL + 't', (Fl_Callback *)replace2_cb},
    {0},

    {0}};

EditorWindow *new_view() {
  EditorWindow *w = new EditorWindow(640, 400, "Simple Text Editor");

  Fl_Menu_Bar *m = new Fl_Menu_Bar(0, 0, 640, 30);
  m->copy(menuitems);

  w->editor = new Fl_Text_Editor(0, 30, 640, 370);
  w->editor->buffer(textbuf);

  textbuf->add_modify_callback(changed_cb, w);
  textbuf->call_modify_callbacks();
  w->editor->textfont(FL_COURIER);

  w->add(m);
  w->add(w->editor);
  w->end();

  return w;
}

int main(int argc, char **argv) {
  textbuf = new Fl_Text_Buffer();

  Fl_Window *window = new_view();

  window->show(1, argv);

  if (argc > 1)
    load_file(argv[1], -1);

  return Fl::run();
}
