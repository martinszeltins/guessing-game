#pragma once

#include <adwaita.h>

G_BEGIN_DECLS

#define GUESSINGGAME_TYPE_APPLICATION (guessinggame_application_get_type())

G_DECLARE_FINAL_TYPE (GuessinggameApplication, guessinggame_application, GUESSINGGAME, APPLICATION, AdwApplication)

GuessinggameApplication *guessinggame_application_new (const char        *application_id,
                                                       GApplicationFlags  flags);

G_END_DECLS
