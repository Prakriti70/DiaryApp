// main.cpp
/*#include <gtkmm.h>
#include "LoginWindow.h"
#include "Utils.h"

int main(int argc, char* argv[]) {
    auto app = Gtk::Application::create("org.gtkmm.diaryapp");

    // Global CSS for consistent look
    auto css_provider = Gtk::CssProvider::create();
    css_provider->load_from_data(R"(
        window {
            background-color: #62a8dd;
        }
        button {
            background-color: #4a6fa5;
            color: black;
            font-weight: bold;
            border-radius: 5px;
            padding: 10px;
        }
        button:hover {
            background-color: #5a7fb5;
        }
        entry {
            background-color: white;
            color: black;
            font-size: 16px;
            border-radius: 5px;
            padding: 8px;
        }
        label {
            color: black;
        }
        textview, .text-container {
            color: black;
            background-color: white;
        }
        scrolledwindow {
            background-color: white;
            border-radius: 5px;
        }
        combobox {
            color: black;
            background-color: white;
        }
    )");

    auto display = Gdk::Display::get_default();
    Gtk::StyleContext::add_provider_for_display(display, css_provider, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    // Create the login window
    LoginWindow login_window(app);

    // Show the login window
    login_window.show();

    // Run the application (no arguments in GTK4)
    return app->run();
}*/
#include <gtkmm.h>
#include "LoginWindow.h"

int main(int argc, char* argv[]) {
    // Create the Gtk Application
    auto app = Gtk::Application::create("org.gtkmm.diaryapp");

    // Create the login window on the stack
    LoginWindow login_window(app);
    login_window.show(); // show the login window

    // Run the application (will keep running until all windows are closed)
    return app->run();
}
