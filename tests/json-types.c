#include "json.h"

typedef gboolean (*JsonHasType) ( JsonNode *, const gchar * );

static void test_json_has_types ( void )
{
  JsonNode *root = Json_get_from_string (
    "{\"string\":\"\", \"int\":0, \"large\":9223372036854775807, \"bool\":false,"
    "\"double\":0.0, \"null\":null, \"object\":{}, \"array\":[]}" );
  g_assert_nonnull ( root );

  const struct { const gchar *name; gboolean expected[4]; } cases[] = {
    { "string",  { TRUE,  FALSE, FALSE, FALSE } },
    { "int",     { FALSE, TRUE,  FALSE, FALSE } },
    { "large",   { FALSE, TRUE,  FALSE, FALSE } },
    { "bool",    { FALSE, FALSE, TRUE,  FALSE } },
    { "double",  { FALSE, FALSE, FALSE, TRUE  } },
    { "null",    { FALSE, FALSE, FALSE, FALSE } },
    { "object",  { FALSE, FALSE, FALSE, FALSE } },
    { "array",   { FALSE, FALSE, FALSE, FALSE } },
    { "missing", { FALSE, FALSE, FALSE, FALSE } }
  };
  JsonHasType checks[] = { Json_has_string, Json_has_int, Json_has_bool, Json_has_double };
  for (guint i = 0; i < G_N_ELEMENTS ( cases ); i++)
    for (guint j = 0; j < G_N_ELEMENTS ( checks ); j++)
      g_assert_cmpint ( checks[j] ( root, cases[i].name ), ==, cases[i].expected[j] );

  JsonNode *scalar = json_node_new ( JSON_NODE_VALUE );
  json_node_set_int ( scalar, 1 );
  for (guint j = 0; j < G_N_ELEMENTS ( checks ); j++)
   { g_assert_false ( checks[j] ( NULL, "int" ) );
     g_assert_false ( checks[j] ( root, NULL ) );
     g_assert_false ( checks[j] ( scalar, "int" ) );
   }
  json_node_unref ( scalar );
  Json_unref ( root );
}

int main ( int argc, char **argv )
{
  g_test_init ( &argc, &argv, NULL );
  g_test_add_func ( "/json/has-types", test_json_has_types );
  return g_test_run ();
}
