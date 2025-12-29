#include "LoginWindow.h"
#include "Utils.h"

// LoginWindow::LoginWindow(const Glib::RefPtr<Gtk::Application>& app_) : app(app_) {
//     correct_password = read_password();

//     set_title("Login");
//     set_default_size(600, 400);
//     set_resizable(false);
//     set_hide_on_close(false);

//     vbox.set_margin(20);
//     vbox.set_spacing(20);

//     password_entry.set_visibility(false);
//     password_entry.set_placeholder_text("Enter password");
//     vbox.append(password_entry);

//     login_button.set_label("Login");
//     forgot_button.set_label("Forgot Password?");
//     vbox.append(login_button);
//     vbox.append(forgot_button);

//     set_child(vbox);

//     login_button.signal_clicked().connect(sigc::mem_fun(*this, &LoginWindow::on_login_clicked));
//     forgot_button.signal_clicked().connect(sigc::mem_fun(*this, &LoginWindow::on_forgot_password_clicked));
// }
LoginWindow::LoginWindow(const Glib::RefPtr<Gtk::Application>& app_)
    : app(app_) {

    correct_password = read_password();

    set_title("Login");
    set_default_size(600, 400);
    set_resizable(false);

    // FIX: keep window alive, remove the old hide-on-close
    // set_hide_on_close(true);   // REMOVE or comment this out

    vbox.set_margin(20);
    vbox.set_spacing(20);

    password_entry.set_visibility(false);
    password_entry.set_placeholder_text("Enter password");
    password_entry.set_size_request(300, 40);

    login_button.set_label("Login");
    forgot_button.set_label("Forgot Password?");
    login_button.set_size_request(200, 50);
    forgot_button.set_size_request(200, 50);

    vbox.append(password_entry);
    vbox.append(login_button);
    vbox.append(forgot_button);

    set_child(vbox);

    // Connect signals
    login_button.signal_clicked().connect(sigc::mem_fun(*this, &LoginWindow::on_login_clicked));
    forgot_button.signal_clicked().connect(sigc::mem_fun(*this, &LoginWindow::on_forgot_password_clicked));
}

void LoginWindow::show_message(const Glib::ustring& title, const Glib::ustring& message, Gtk::MessageType type) {
    auto dialog = new Gtk::MessageDialog(*this, message, false, type, Gtk::ButtonsType::OK, true);
    dialog->set_title(title);
    dialog->set_modal(true);
    dialog->set_transient_for(*this);
    dialog->signal_response().connect([dialog](int){ dialog->hide(); delete dialog; });
    dialog->show();
}

void LoginWindow::on_login_clicked() {
    if (password_entry.get_text() == correct_password) {
        show_message("Login", "Login successful!", Gtk::MessageType::INFO);
        close();
        diary_menu = new DiaryMenuWindow();
        app->add_window(*diary_menu);
        diary_menu->show();
    } else {
        show_message("Login", "Incorrect password!", Gtk::MessageType::ERROR);
    }
}

void LoginWindow::on_forgot_password_clicked() {
    auto dialog = new Gtk::Dialog("Reset Password", *this);
    dialog->add_button("Cancel", Gtk::ResponseType::CANCEL);
    dialog->add_button("Reset", Gtk::ResponseType::OK);
    dialog->set_modal(true);
    dialog->set_transient_for(*this);

    auto new_pass_entry = Gtk::make_managed<Gtk::Entry>();
    new_pass_entry->set_visibility(false);
    new_pass_entry->set_placeholder_text("Enter new password");
    dialog->get_content_area()->append(*new_pass_entry);

    dialog->signal_response().connect([this, dialog, new_pass_entry](int response_id){
        if (response_id == Gtk::ResponseType::OK) {
            std::string new_pass = new_pass_entry->get_text();
            if (!new_pass.empty()) {
                correct_password = new_pass;
                save_password(correct_password);
                show_message("Success", "Password reset successfully!", Gtk::MessageType::INFO);
            } else {
                show_message("Error", "Password cannot be empty!", Gtk::MessageType::ERROR);
            }
        }
        dialog->close();
        delete dialog;
    });

    dialog->show();
}
