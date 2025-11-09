#include "config.h"
#include <glib/gi18n.h>
#include "guessinggame-application.h"
#include "guessinggame-window.h"

struct _GuessinggameApplication
{
	AdwApplication parent_instance;
};

G_DEFINE_FINAL_TYPE (GuessinggameApplication, guessinggame_application, ADW_TYPE_APPLICATION)

GuessinggameApplication *
guessinggame_application_new (const char        *application_id,
                              GApplicationFlags  flags)
{
	g_return_val_if_fail (application_id != NULL, NULL);

	return g_object_new (GUESSINGGAME_TYPE_APPLICATION,
	                     "application-id", application_id,
	                     "flags", flags,
	                     "resource-base-path", "/lv/martinsz/GuessingGame",
	                     NULL);
}

static void
guessinggame_application_activate (GApplication *app)
{
	GtkWindow *window;

	g_assert (GUESSINGGAME_IS_APPLICATION (app));

	window = gtk_application_get_active_window (GTK_APPLICATION (app));

	if (window == NULL)
		window = g_object_new (GUESSINGGAME_TYPE_WINDOW,
		                       "application", app,
		                       NULL);

	gtk_window_present (window);
}

static void
guessinggame_application_class_init (GuessinggameApplicationClass *klass)
{
	GApplicationClass *app_class = G_APPLICATION_CLASS (klass);

	app_class->activate = guessinggame_application_activate;
}

static void
guessinggame_application_about_action (GSimpleAction *action,
                                       GVariant      *parameter,
                                       gpointer       user_data)
{
	static const char *developers[] = {"martins", NULL};
	GuessinggameApplication *self = user_data;
	GtkWindow *window = NULL;

	g_assert (GUESSINGGAME_IS_APPLICATION (self));

	window = gtk_application_get_active_window (GTK_APPLICATION (self));

	adw_show_about_dialog (GTK_WIDGET (window),
	                       "application-name", "guessinggame",
	                       "application-icon", "lv.martinsz.GuessingGame",
	                       "developer-name", "martins",
	                       "translator-credits", _("translator-credits"),
	                       "version", "0.1.0",
	                       "developers", developers,
	                       "copyright", "© 2025 martins",
	                       NULL);
}

static void
guessinggame_application_quit_action (GSimpleAction *action,
                                      GVariant      *parameter,
                                      gpointer       user_data)
{
	GuessinggameApplication *self = user_data;

	g_assert (GUESSINGGAME_IS_APPLICATION (self));

	g_application_quit (G_APPLICATION (self));
}

static const GActionEntry app_actions[] = {
	{ "quit", guessinggame_application_quit_action },
	{ "about", guessinggame_application_about_action },
};

static void
guessinggame_application_init (GuessinggameApplication *self)
{
	g_action_map_add_action_entries (G_ACTION_MAP (self),
	                                 app_actions,
	                                 G_N_ELEMENTS (app_actions),
	                                 self);
	gtk_application_set_accels_for_action (GTK_APPLICATION (self),
	                                       "app.quit",
	                                       (const char *[]) { "<control>q", NULL });
}
