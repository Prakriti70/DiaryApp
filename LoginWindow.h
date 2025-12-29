#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <gtkmm.h>
#include <string>
#include "DiaryMenuWindow.h"

class LoginWindow : public Gtk::Window {
public:
    LoginWindow(const Glib::RefPtr<Gtk::Application>& app_);
    virtual ~LoginWindow() {}

private:
    Glib::RefPtr<Gtk::Application> app;
    Gtk::Box vbox{Gtk::Orientation::VERTICAL};
    Gtk::Entry password_entry;
    Gtk::Button login_button;
    Gtk::Button forgot_button;

    std::string correct_password;
    DiaryMenuWindow* diary_menu = nullptr;

    void show_message(const Glib::ustring& title, const Glib::ustring& message, Gtk::MessageType type);
    void on_login_clicked();
    void on_forgot_password_clicked();
};

#endif // LOGINWINDOW_H
