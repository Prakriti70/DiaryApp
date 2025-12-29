#ifndef DIARYMENUWINDOW_H
#define DIARYMENUWINDOW_H

#include <gtkmm.h>
#include "TodoListWindow.h"

class DiaryMenuWindow : public Gtk::Window {
public:
    DiaryMenuWindow();
    virtual ~DiaryMenuWindow() {}

private:
    Gtk::Box vbox{Gtk::Orientation::VERTICAL};
    Gtk::Button add_button{"Add Entry"};
    Gtk::Button view_button{"View Entries"};
    Gtk::Button edit_button{"Edit Entry"};
    Gtk::Button delete_button{"Delete Entry"};
    Gtk::Button todo_button{"Todo List"};

    TodoListWindow* todo_list_window = nullptr;

    void on_add();
    void on_view();
    void on_edit();
    void on_delete();
    void on_todo_list();
};

#endif // DIARYMENUWINDOW_H
