/* guessinggame-window.c
 *
 * Copyright 2025 martins
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "config.h"

#include "guessinggame-window.h"
#include "game-engine.h"
#include "game-controller.h"
#include "static-word-repository.h"

struct _GuessinggameWindow
{
	AdwApplicationWindow  parent_instance;

	/* Template widgets */
	GtkLabel            *display_label;
	GtkLabel            *result_label;
	GtkEntry            *guess_entry;
	GtkButton           *start_button;
	GtkButton           *guess_button;
	GtkButton           *reset_button;
	
	/* Game components */
	WordRepository      *word_repository;
	GameEngine          *game_engine;
	GameController      *game_controller;
};

G_DEFINE_FINAL_TYPE (GuessinggameWindow, guessinggame_window, ADW_TYPE_APPLICATION_WINDOW)

/* Signal handlers for UI events */
static void on_start_button_clicked (GtkButton *button, GuessinggameWindow *self);
static void on_guess_button_clicked (GtkButton *button, GuessinggameWindow *self);
static void on_reset_button_clicked (GtkButton *button, GuessinggameWindow *self);
static void on_guess_entry_changed (GtkEditable *editable, GuessinggameWindow *self);
static void on_guess_entry_activate (GtkEntry *entry, GuessinggameWindow *self);

/* UI update functions for game controller */
static void update_display_label (gpointer target, const char *text);
static void update_result_label (gpointer target, const char *text);
static void update_button_sensitivity (gpointer target, gboolean start_sensitive, gboolean guess_sensitive);

/* GObject methods */
static void guessinggame_window_finalize (GObject *object);

static void
guessinggame_window_class_init (GuessinggameWindowClass *klass)
{
	GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);
	GObjectClass *object_class = G_OBJECT_CLASS (klass);

	/* Add finalize method */
	object_class->finalize = guessinggame_window_finalize;

	gtk_widget_class_set_template_from_resource (widget_class, "/lv/martinsz/GuessingGame/guessinggame-window.ui");
	
	/* Bind template children */
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, display_label);
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, result_label);
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, guess_entry);
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, start_button);
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, guess_button);
	gtk_widget_class_bind_template_child (widget_class, GuessinggameWindow, reset_button);
	
	/* Bind signal handlers */
	gtk_widget_class_bind_template_callback (widget_class, on_start_button_clicked);
	gtk_widget_class_bind_template_callback (widget_class, on_guess_button_clicked);
	gtk_widget_class_bind_template_callback (widget_class, on_reset_button_clicked);
	gtk_widget_class_bind_template_callback (widget_class, on_guess_entry_changed);
	gtk_widget_class_bind_template_callback (widget_class, on_guess_entry_activate);
}

static void
guessinggame_window_finalize (GObject *object)
{
	GuessinggameWindow *self = GUESSINGGAME_WINDOW (object);
	
	/* Clean up game components */
	g_clear_object (&self->game_controller);
	g_clear_object (&self->game_engine);
	g_clear_object (&self->word_repository);
	
	G_OBJECT_CLASS (guessinggame_window_parent_class)->finalize (object);
}

static void
guessinggame_window_init (GuessinggameWindow *self)
{
	gtk_widget_init_template (GTK_WIDGET (self));
	
	/* Initialize game components following Dependency Injection pattern */
	
	/* 1. Create word repository (lowest dependency) */
	self->word_repository = WORD_REPOSITORY (static_word_repository_new ());
	
	/* 2. Create game engine (depends on word repository) */
	self->game_engine = game_engine_new (self->word_repository);
	
	/* 3. Create game controller (depends on game engine) */
	self->game_controller = game_controller_new (self->game_engine);
	
	/* 4. Configure controller to update our UI */
	game_controller_set_display_label (self->game_controller, 
	                                   update_display_label, 
	                                   self->display_label);
	
	game_controller_set_result_label (self->game_controller,
	                                 update_result_label,
	                                 self->result_label);
	
	game_controller_set_button_sensitivity (self->game_controller,
	                                       update_button_sensitivity,
	                                       self);
}

/* Signal Handlers */

static void
on_start_button_clicked (GtkButton *button, GuessinggameWindow *self)
{
	game_controller_on_start_clicked (self->game_controller);
	
	/* Focus the entry field when game starts */
	gtk_widget_grab_focus (GTK_WIDGET (self->guess_entry));
}

static void
on_guess_button_clicked (GtkButton *button, GuessinggameWindow *self)
{
	game_controller_on_guess_clicked (self->game_controller);
}

static void
on_reset_button_clicked (GtkButton *button, GuessinggameWindow *self)
{
	game_controller_on_reset_clicked (self->game_controller);
	
	/* Clear the entry field */
	gtk_editable_set_text (GTK_EDITABLE (self->guess_entry), "");
}

static void
on_guess_entry_changed (GtkEditable *editable, GuessinggameWindow *self)
{
	const char *text = gtk_editable_get_text (editable);
	game_controller_on_input_changed (self->game_controller, text);
}

static void
on_guess_entry_activate (GtkEntry *entry, GuessinggameWindow *self)
{
	/* Allow Enter key to submit guess */
	game_controller_on_guess_clicked (self->game_controller);
}

/* UI Update Functions (Strategy Pattern implementations) */

static void
update_display_label (gpointer target, const char *text)
{
	GtkLabel *label = GTK_LABEL (target);
	gtk_label_set_text (label, text ? text : "");
}

static void
update_result_label (gpointer target, const char *text)
{
	GtkLabel *label = GTK_LABEL (target);
	gtk_label_set_text (label, text ? text : "");
}

static void
update_button_sensitivity (gpointer target, gboolean start_sensitive, gboolean guess_sensitive)
{
	GuessinggameWindow *self = GUESSINGGAME_WINDOW (target);
	
	gtk_widget_set_sensitive (GTK_WIDGET (self->start_button), start_sensitive);
	gtk_widget_set_sensitive (GTK_WIDGET (self->guess_button), guess_sensitive);
	gtk_widget_set_sensitive (GTK_WIDGET (self->guess_entry), guess_sensitive);
}
