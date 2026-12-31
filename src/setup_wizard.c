#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

static GtkWidget *stack, *btn_back, *btn_next, *progress_bar, *status_label, *chk_boot, *chk_autostart;
static int selected_era = 3, logo_choice = 0;
static char *custom_logo_path = NULL;

static const char *SETUP_CSS =
    "#wizard-win { background-color: #f5f5f7; color: #1d1d1f; font-family: 'SF Pro Display', 'Cantarell', sans-serif; }"
    "#header-title { font-size: 22px; font-weight: 700; color: #1d1d1f; }"
    "#sub-title { font-size: 13px; color: #6e6e73; }"
    "#card-box { background: #ffffff; border: 1px solid #d2d2d7; border-radius: 12px; padding: 16px; }"
    "#primary-btn { background: #0071e3; color: #ffffff; border-radius: 8px; padding: 8px 20px; font-weight: 600; border: none; }"
    "#secondary-btn { background: #e5e5ea; color: #1d1d1f; border-radius: 8px; padding: 8px 16px; border: none; }";

static void save_config_and_install(void) {
    char *cfg_dir = g_build_filename(g_get_user_config_dir(), "cupertinoshell", NULL);
    g_mkdir_with_parents(cfg_dir, 0755);

    char *conf_file = g_build_filename(cfg_dir, "settings.conf", NULL);
    char *conf_data = g_strdup_printf("era=%d\nlogo_choice=%d\n", selected_era, logo_choice);
    g_file_set_contents(conf_file, conf_data, -1, NULL);
    g_free(conf_data); g_free(conf_file);

    char *dest_logo = g_build_filename(cfg_dir, "logo.svg", NULL);
    if (logo_choice == 2 && custom_logo_path) {
        char *cp_cmd = g_strdup_printf("cp '%s' '%s/custom_logo.png'", custom_logo_path, cfg_dir);
        system(cp_cmd); g_free(cp_cmd);
    } else {
        const char *src_svg = (logo_choice == 1) ? "assets/logo_happymac.svg" : "assets/logo_command.svg";
        char *cp_cmd = g_strdup_printf("cp '%s' '%s'", src_svg, dest_logo);
        system(cp_cmd); g_free(cp_cmd);
    }
    g_free(dest_logo);

    char *auto_dir = g_build_filename(g_get_user_config_dir(), "autostart", NULL);
    g_mkdir_with_parents(auto_dir, 0755);
    char *desktop_file = g_build_filename(auto_dir, "cupertinoshell.desktop", NULL);

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(chk_autostart))) {
        char *cwd = g_get_current_dir();
        char *entry = g_strdup_printf("[Desktop Entry]\nType=Application\nName=CupertinoShell\nExec=%s/cupertinoshell\nX-GNOME-Autostart-enabled=true\n", cwd);
        g_file_set_contents(desktop_file, entry, -1, NULL);
        g_free(entry); g_free(cwd);
    } else {
        remove(desktop_file);
    }
    g_free(desktop_file); g_free(auto_dir);

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(chk_boot))) {
        gtk_label_set_text(GTK_LABEL(status_label), "Installing macOS Boot Screen & updating initramfs...");
        while (gtk_events_pending()) gtk_main_iteration();
        char *boot_cmd = g_strdup_printf(
            "pkexec bash -c 'THEME=/usr/share/plymouth/themes/cupertinoshell; mkdir -p $THEME; "
            "cp -f boot/out/*.png boot/cupertinoshell.plymouth $THEME/; "
            "cp -f --remove-destination $THEME/logo_era_%d.png $THEME/active_logo.png; "
            "plymouth-set-default-theme cupertinoshell; dracut -f /boot/initramfs-$(uname -r).img $(uname -r)'",
            selected_era
        );
        system(boot_cmd); g_free(boot_cmd);
    }
    g_free(cfg_dir);
}

static void on_era_toggled(GtkToggleButton *b, gpointer d) { if (gtk_toggle_button_get_active(b)) selected_era = GPOINTER_TO_INT(d); }
static void on_logo_toggled(GtkToggleButton *b, gpointer d) { if (gtk_toggle_button_get_active(b)) logo_choice = GPOINTER_TO_INT(d); }

static void on_browse_logo(GtkWidget *w, gpointer parent) {
    GtkWidget *dlg = gtk_file_chooser_dialog_new("Select Custom Logo", GTK_WINDOW(parent), GTK_FILE_CHOOSER_ACTION_OPEN, "_Cancel", GTK_RESPONSE_CANCEL, "_Open", GTK_RESPONSE_ACCEPT, NULL);
    if (gtk_dialog_run(GTK_DIALOG(dlg)) == GTK_RESPONSE_ACCEPT) {
        g_free(custom_logo_path);
        custom_logo_path = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dlg));
        logo_choice = 2;
        gtk_button_set_label(GTK_BUTTON(w), g_path_get_basename(custom_logo_path));
    }
    gtk_widget_destroy(dlg);
}

static void on_next_clicked(GtkWidget *w, gpointer data) {
    const char *cur = gtk_stack_get_visible_child_name(GTK_STACK(stack));
    if (g_strcmp0(cur, "welcome") == 0) {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "era");
        gtk_widget_set_sensitive(btn_back, TRUE);
    } else if (g_strcmp0(cur, "era") == 0) {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "system");
        gtk_button_set_label(GTK_BUTTON(btn_next), "Install & Apply");
    } else if (g_strcmp0(cur, "system") == 0) {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "install");
        gtk_widget_set_sensitive(btn_back, FALSE);
        gtk_widget_set_sensitive(btn_next, FALSE);
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 0.4);
        while (gtk_events_pending()) gtk_main_iteration();
        save_config_and_install();
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 1.0);
        gtk_label_set_text(GTK_LABEL(status_label), "Setup Complete! CupertinoShell is ready.");
        gtk_button_set_label(GTK_BUTTON(btn_next), "Launch CupertinoShell");
        gtk_widget_set_sensitive(btn_next, TRUE);
    } else {
        g_spawn_command_line_async("cupertinoshell", NULL);
        gtk_main_quit();
    }
}

static void on_back_clicked(GtkWidget *w, gpointer data) {
    const char *cur = gtk_stack_get_visible_child_name(GTK_STACK(stack));
    if (g_strcmp0(cur, "era") == 0) {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "welcome");
        gtk_widget_set_sensitive(btn_back, FALSE);
    } else if (g_strcmp0(cur, "system") == 0) {
        gtk_stack_set_visible_child_name(GTK_STACK(stack), "era");
        gtk_button_set_label(GTK_BUTTON(btn_next), "Continue");
    }
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css, SETUP_CSS, -1, NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_USER);

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_widget_set_name(win, "wizard-win");
    gtk_window_set_title(GTK_WINDOW(win), "CupertinoShell Setup Assistant");
    gtk_window_set_icon_from_file(GTK_WINDOW(win), "assets/setup_icon.svg", NULL);
    gtk_window_set_default_size(GTK_WINDOW(win), 620, 440);
    gtk_window_set_position(GTK_WINDOW(win), GTK_WIN_POS_CENTER);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *main_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_container_set_border_width(GTK_CONTAINER(main_vbox), 24);
    gtk_container_add(GTK_CONTAINER(win), main_vbox);

    stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_box_pack_start(GTK_BOX(main_vbox), stack, TRUE, TRUE, 0);

    GtkWidget *p_welcome = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_widget_set_valign(p_welcome, GTK_ALIGN_CENTER);
    GdkPixbuf *hero = gdk_pixbuf_new_from_file_at_scale("assets/logo_command.svg", 64, 64, TRUE, NULL);
    if (hero) gtk_box_pack_start(GTK_BOX(p_welcome), gtk_image_new_from_pixbuf(hero), FALSE, FALSE, 4);
    GtkWidget *t1 = gtk_label_new("Welcome to CupertinoShell");
    gtk_widget_set_name(t1, "header-title");
    GtkWidget *s1 = gtk_label_new("Configure your macOS-inspired Boot Screen, Lock Screen, Top Bar & Dock.");
    gtk_widget_set_name(s1, "sub-title");
    gtk_box_pack_start(GTK_BOX(p_welcome), t1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(p_welcome), s1, FALSE, FALSE, 0);
    gtk_stack_add_named(GTK_STACK(stack), p_welcome, "welcome");

    GtkWidget *p_era = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    GtkWidget *t2 = gtk_label_new("Choose Your macOS Era & Emblem");
    gtk_widget_set_name(t2, "header-title");
    gtk_box_pack_start(GTK_BOX(p_era), t2, FALSE, FALSE, 0);

    GtkWidget *card_era = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_name(card_era, "card-box");
    const char *eras[] = {
        "OS X Classic (10.9 Mavericks — 3D Reflective Dock & Silver Bar)",
        "macOS High Sierra (10.13 — Frosted Light Bar & Mountain Silhouette)",
        "macOS Monterey (12 — Vibrant Rounded Pill Dock & Magenta Waves)",
        "macOS Tahoe (Liquid Glass — Specular Glass Rim & Refraction)"
    };
    GtkWidget *r_era = NULL;
    for (int i = 0; i < 4; i++) {
        r_era = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(r_era), eras[i]);
        if (i == 3) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(r_era), TRUE);
        g_signal_connect(r_era, "toggled", G_CALLBACK(on_era_toggled), GINT_TO_POINTER(i));
        gtk_box_pack_start(GTK_BOX(card_era), r_era, FALSE, FALSE, 2);
    }
    gtk_box_pack_start(GTK_BOX(p_era), card_era, FALSE, FALSE, 0);

    GtkWidget *logo_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *r_l0 = gtk_radio_button_new_with_label(NULL, "Command (⌘) Logo");
GtkWidget *r_l1 = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(r_l0), "Happy Mac Logo");
GtkWidget *btn_custom = gtk_button_new_with_label("Browse Custom Logo...");
g_signal_connect(r_l0, "toggled", G_CALLBACK(on_logo_toggled), GINT_TO_POINTER(0));
g_signal_connect(r_l1, "toggled", G_CALLBACK(on_logo_toggled), GINT_TO_POINTER(1));
g_signal_connect(btn_custom, "clicked", G_CALLBACK(on_browse_logo), win);
gtk_box_pack_start(GTK_BOX(logo_row), r_l0, FALSE, FALSE, 0);
gtk_box_pack_start(GTK_BOX(logo_row), r_l1, FALSE, FALSE, 0);
gtk_box_pack_start(GTK_BOX(logo_row), btn_custom, FALSE, FALSE, 0);
gtk_box_pack_start(GTK_BOX(p_era), logo_row, FALSE, FALSE, 4);
gtk_stack_add_named(GTK_STACK(stack), p_era, "era");
GtkWidget *p_sys = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
GtkWidget *t3 = gtk_label_new("System Integration");
gtk_widget_set_name(t3, "header-title");
gtk_box_pack_start(GTK_BOX(p_sys), t3, FALSE, FALSE, 0);
GtkWidget *card_sys = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
gtk_widget_set_name(card_sys, "card-box");
chk_boot = gtk_check_button_new_with_label("Install Era-Syncing macOS Boot Screen (Plymouth)");
gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(chk_boot), TRUE);
chk_autostart = gtk_check_button_new_with_label("Start CupertinoShell automatically when I log in");
gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(chk_autostart), TRUE);
gtk_box_pack_start(GTK_BOX(card_sys), chk_boot, FALSE, FALSE, 4);
gtk_box_pack_start(GTK_BOX(card_sys), chk_autostart, FALSE, FALSE, 4);
gtk_box_pack_start(GTK_BOX(p_sys), card_sys, FALSE, FALSE, 0);
gtk_stack_add_named(GTK_STACK(stack), p_sys, "system");
GtkWidget *p_inst = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
gtk_widget_set_valign(p_inst, GTK_ALIGN_CENTER);
status_label = gtk_label_new("Applying your CupertinoShell configuration...");
progress_bar = gtk_progress_bar_new();
gtk_box_pack_start(GTK_BOX(p_inst), status_label, FALSE, FALSE, 4);
gtk_box_pack_start(GTK_BOX(p_inst), progress_bar, FALSE, FALSE, 4);
gtk_stack_add_named(GTK_STACK(stack), p_inst, "install");
GtkWidget *nav_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
btn_back = gtk_button_new_with_label("Back");
gtk_widget_set_name(btn_back, "secondary-btn");
gtk_widget_set_sensitive(btn_back, FALSE);
btn_next = gtk_button_new_with_label("Continue");
gtk_widget_set_name(btn_next, "primary-btn");
g_signal_connect(btn_back, "clicked", G_CALLBACK(on_back_clicked), NULL);
g_signal_connect(btn_next, "clicked", G_CALLBACK(on_next_clicked), NULL);
gtk_box_pack_start(GTK_BOX(nav_box), btn_back, FALSE, FALSE, 0);
gtk_box_pack_end(GTK_BOX(nav_box), btn_next, FALSE, FALSE, 0);
gtk_box_pack_end(GTK_BOX(main_vbox), nav_box, FALSE, FALSE, 0);
gtk_widget_show_all(win);
gtk_main();
return 0;
}
