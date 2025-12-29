#ifndef TODOLISTWINDOW_H
#define TODOLISTWINDOW_H

#include <gtkmm.h>
#include <vector>
#include <memory>

struct Task {
    Gtk::CheckButton* check_button;
    Gtk::Label* label;
    Gtk::Box* hbox;
};

class TodoListWindow : public Gtk::Window {
public:
    TodoListWindow();
    virtual ~TodoListWindow();

private:
    Gtk::Box vbox{Gtk::Orientation::VERTICAL, 6};
    Gtk::Box input_box{Gtk::Orientation::HORIZONTAL, 6};
    Gtk::Entry task_entry;
    Gtk::Button add_task_button{"Add Task"};
    Gtk::ScrolledWindow scrolled_window;
    Gtk::Box tasks_box{Gtk::Orientation::VERTICAL, 6};
    std::vector<std::shared_ptr<Task>> tasks;

    void on_add_task();
    void on_task_toggled(std::shared_ptr<Task> task);
    void load_tasks_from_file();
    void save_tasks_to_file();
};

#endif // TODOLISTWINDOW_H
