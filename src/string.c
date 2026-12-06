/******************************************************************************************************************************/
/* src/string.c    Helpers de sanitization de chaine — abls-libs                                                              */
/* Projet Abls-Habitat version 1.0       Gestion d'habitat                                                24.07.2026          */
/* Auteur: LEFEVRE Sebastien                                                                                                  */
/******************************************************************************************************************************/
/*
 * string.c
 * This file is part of Abls-Habitat
 *
 * Copyright (C) 1988-2026 - Sebastien LEFEVRE
 *
 * Abls-Libs is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * Abls-Libs is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Abls-Libs; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor,
 * Boston, MA  02110-1301  USA
 */

 #include <glib.h>
 #include "string.h"

/******************************************************************************************************************************/
/* String_to_alphanum: Remplace en place tous les caracteres non alphanumeriques ASCII par '_'                                */
/* Entrée: chaine a sanitiser                                                                                                 */
/* Sortie: néant                                                                                                              */
/******************************************************************************************************************************/
void String_to_alphanum ( gchar *str )
 { if (!str) return;
   g_strcanon( str, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", '_');
 }

/******************************************************************************************************************************/
/* String_is_alphanum: Vérifie si la chaine ne contient que des caracteres alphanumeriques ASCII ou '_'                       */
/* Entrée: chaine a verifier                                                                                                  */
/* Sortie: TRUE si la chaine est alphanumerique, FALSE sinon                                                                  */
/******************************************************************************************************************************/
gboolean String_is_alphanum ( gchar *str )
 { if (str == NULL) return FALSE;
   for (gint i = 0; str[i] != '\0'; i++)
    { gchar c = str[i];
      if (! ( g_ascii_isalnum(str[i]) || c == '_' )) return(FALSE);
    }
   return(TRUE);
 }

/******************************************************************************************************************************/
/* String_is_valid_tech_id: Valide un identifiant technique de 1 a 32 caracteres ASCII alphanumeriques ou '_'                  */
/* Entree: identifiant technique a verifier                                                                                   */
/* Sortie: TRUE si l'identifiant est valide, FALSE sinon                                                                       */
/******************************************************************************************************************************/
gboolean String_is_valid_tech_id ( gchar *str )
 { if (!str || !*str || strlen(str) > 32) return(FALSE);
   return(String_is_alphanum(str));
 }

/******************************************************************************************************************************/
/* String_is_valid_acronyme: Valide un acronyme de 1 a 64 caracteres ASCII alphanumeriques ou '_'                              */
/* Entree: acronyme a verifier                                                                                                 */
/* Sortie: TRUE si l'acronyme est valide, FALSE sinon                                                                          */
/******************************************************************************************************************************/
gboolean String_is_valid_acronyme ( gchar *str )
 { if (!str || !*str || strlen(str) > 64) return(FALSE);
   return(String_is_alphanum(str));
 }
/*----------------------------------------------------------------------------------------------------------------------------*/
