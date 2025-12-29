#include "DiaryMenuWindow.h"
#include "Utils.h"
#include <fstream>
#include <sstream>

DiaryMenuWindow::DiaryMenuWindow() {
    set_title("Diary Menu");
    set_default_size(600, 400);

    vbox.set_margin(20);
    vbox.set_spacing(20);

    vbox.append(add_button);
    vbox.append(view_button);
    vbox.append(edit_button);
    vbox.append(delete_button);
    vbox.append(todo_button);

    set_child(vbox);

    add_button.signal_clicked().connect(sigc::mem_fun(*this, &DiaryMenuWindow::on_add));
    view_button.signal_clicked().connect(sigc::mem_fun(*this, &DiaryMenuWindow::on_view));
    edit_button.signal_clicked().connect(sigc::mem_fun(*this, &DiaryMenuWindow::on_edit));
    delete_button.signal_clicked().connect(sigc::mem_fun(*this, &DiaryMenuWindow::on_delete));
    todo_button.signal_clicked().connect(sigc::mem_fun(*this, &DiaryMenuWindow::on_todo_list));
}

void DiaryMenuWindow::on_add() {
    auto dialog = new Gtk::Dialog("Add Entry", *this);
    dialog->add_button("Cancel", Gtk::ResponseType::CANCEL);
    dialog->add_button("Save", Gtk::ResponseType::OK);
    auto textview = Gtk::make_managed<Gtk::TextView>();
    dialog->get_content_area()->append(*textview);

    dialog->signal_response().connect([dialog, textview](int response_id){
        if (response_id == Gtk::ResponseType::OK) {
            std::string content = textview->get_buffer()->get_text();
            if (!content.empty()) {
                std::ofstream file("diary.txt", std::ios::app);
                file << get_current_timestamp() + " " + content << "\n";
            }
        }
        dialog->close();
        delete dialog;
    });

    dialog->show();
}

void DiaryMenuWindow::on_view() {
    auto entries = read_entries();
    auto dialog = new Gtk::Dialog("View Entries", *this);
    dialog->add_button("Close", Gtk::ResponseType::CLOSE);
    auto textview = Gtk::make_managed<Gtk::TextView>();
    textview->set_editable(false);
    std::stringstream ss;
    for (size_t i = 0; i < entries.size(); ++i) {
        ss << (i + 1) << ". " << entries[i] << "\n";
    }
    textview->get_buffer()->set_text(ss.str());
    dialog->get_content_area()->append(*textview);

    dialog->signal_response().connect([dialog](int){ dialog->close(); delete dialog; });
    dialog->show();
}

void DiaryMenuWindow::on_edit() {
    auto entries = read_entries();
    if (!entries.empty()) {
        entries[0] += " (edited)";
        save_entries(entries);
    }
}

void DiaryMenuWindow::on_delete() {
    auto entries = read_entries();
    if (!entries.empty()) {
        entries.pop_back();
        save_entries(entries);
    }
}

void DiaryMenuWindow::on_todo_list() {
    if (!todo_list_window)
        todo_list_window = new TodoListWindow();
    todo_list_window->show();
    todo_list_window->present();
}
