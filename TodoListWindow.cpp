#include "TodoListWindow.h"
#include <fstream>
#include <sstream>

const std::string TODO_FILE = "todo.txt";

TodoListWindow::TodoListWindow() {
    set_title("Todo List");
    set_default_size(400, 300);

    input_box.append(task_entry);
    input_box.append(add_task_button);
    add_task_button.signal_clicked().connect(sigc::mem_fun(*this, &TodoListWindow::on_add_task));

    scrolled_window.set_child(tasks_box);
    scrolled_window.set_policy(Gtk::PolicyType::AUTOMATIC, Gtk::PolicyType::AUTOMATIC);

    vbox.append(input_box);
    vbox.append(scrolled_window);

    set_child(vbox);

    load_tasks_from_file();
}

TodoListWindow::~TodoListWindow() {}

void TodoListWindow::on_add_task() {
    std::string text = task_entry.get_text();
    if (text.empty()) return;

    auto hbox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 6);
    auto check = Gtk::make_managed<Gtk::CheckButton>();
    auto label = Gtk::make_managed<Gtk::Label>(text);

    hbox->append(*check);
    hbox->append(*label);
    tasks_box.append(*hbox);

    auto task = std::make_shared<Task>(Task{check, label, hbox});
    tasks.push_back(task);

    check->signal_toggled().connect([this, task](){ on_task_toggled(task); });

    task_entry.set_text("");
    save_tasks_to_file();
}

void TodoListWindow::on_task_toggled(std::shared_ptr<Task> task) {
    std::string text = task->label->get_text();
    if (task->check_button->get_active()) {
        if (text.find(" (done)") == std::string::npos)
            task->label->set_text(text + " (done)");
    } else {
        size_t pos = text.find(" (done)");
        if (pos != std::string::npos)
            task->label->set_text(text.substr(0, pos));
    }
    save_tasks_to_file();
}

void TodoListWindow::load_tasks_from_file() {
    std::ifstream infile(TODO_FILE);
    std::string line;
    while (std::getline(infile, line)) {
        if (line.empty()) continue;
        bool checked = false;
        if (line.size() > 3 && line[0] == '[' && line[1] == 'x') { checked = true; line = line.substr(4); }
        else if (line.size() > 3 && line[0] == '[' && line[1] == ' ') { line = line.substr(4); }

        auto hbox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 6);
        auto check = Gtk::make_managed<Gtk::CheckButton>();
        auto label = Gtk::make_managed<Gtk::Label>(line);

        hbox->append(*check);
        hbox->append(*label);
        tasks_box.append(*hbox);

        auto task = std::make_shared<Task>(Task{check, label, hbox});
        tasks.push_back(task);
        check->set_active(checked);
        check->signal_toggled().connect([this, task](){ on_task_toggled(task); });
    }
}

void TodoListWindow::save_tasks_to_file() {
    std::ofstream outfile(TODO_FILE, std::ios::trunc);
    for (auto& task : tasks) {
        std::string prefix = task->check_button->get_active() ? "[x] " : "[ ] ";
        std::string text = task->label->get_text();
        size_t pos = text.find(" (done)");
        if (pos != std::string::npos) text = text.substr(0, pos);
        outfile << prefix << text << "\n";
    }
}
