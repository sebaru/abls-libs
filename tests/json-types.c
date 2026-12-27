#include "json.h"

static void check_types ( JsonNode *root, const gchar *name, const gboolean expected[4] )
{
  gboolean checked = !expected[0];
  gchar *string_value = Json_check_and_get_string ( root, name, &checked );
  g_assert_cmpint ( checked, ==, expected[0] );
  if (!checked) g_assert_null ( string_value );

  checked = !expected[1];
  gint int_value = Json_check_and_get_int ( root, name, &checked );
  g_assert_cmpint ( checked, ==, expected[1] );
  if (!checked) g_assert_cmpint ( int_value, ==, 0 );

  checked = !expected[2];
  gboolean bool_value = Json_check_and_get_bool ( root, name, &checked );
  g_assert_cmpint ( checked, ==, expected[2] );
  if (!checked) g_assert_false ( bool_value );

  checked = !expected[3];
  gdouble double_value = Json_check_and_get_double ( root, name, &checked );
  g_assert_cmpint ( checked, ==, expected[3] );
  if (!checked) g_assert_cmpfloat ( double_value, ==, 0.0 );
}

static void test_json_check_and_get_types ( void )
{
  JsonNode *root = Json_get_from_string (
    "{\"string\":\"\", \"text\":\"bonjour\", \"int\":0, \"large\":2147483647,"
    "\"out_of_range\":2147483648,"
    "\"bool\":false, \"true\":true, \"double\":0.0, \"fraction\":-1.25,"
    "\"null\":null, \"object\":{}, \"array\":[]}" );
  g_assert_nonnull ( root );

  const struct { const gchar *name; gboolean expected[4]; } cases[] = {
    { "string",  { TRUE,  FALSE, FALSE, FALSE } },
    { "int",     { FALSE, TRUE,  FALSE, FALSE } },
    { "large",        { FALSE, TRUE,  FALSE, FALSE } },
    { "out_of_range", { FALSE, FALSE, FALSE, FALSE } },
    { "bool",    { FALSE, FALSE, TRUE,  FALSE } },
    { "double",  { FALSE, FALSE, FALSE, TRUE  } },
    { "null",    { FALSE, FALSE, FALSE, FALSE } },
    { "object",  { FALSE, FALSE, FALSE, FALSE } },
    { "array",   { FALSE, FALSE, FALSE, FALSE } },
    { "missing", { FALSE, FALSE, FALSE, FALSE } }
  };
  for (guint i = 0; i < G_N_ELEMENTS ( cases ); i++)
    check_types ( root, cases[i].name, cases[i].expected );

  gboolean checked;
  g_assert_cmpstr ( Json_check_and_get_string ( root, "string", &checked ), ==, "" );
  g_assert_true ( checked );
  g_assert_cmpstr ( Json_check_and_get_string ( root, "text", &checked ), ==, "bonjour" );
  g_assert_true ( checked );
  g_assert_cmpint ( Json_check_and_get_int ( root, "int", &checked ), ==, 0 );
  g_assert_true ( checked );
  g_assert_cmpint ( Json_check_and_get_int ( root, "large", &checked ), ==, G_MAXINT );
  g_assert_true ( checked );
  g_assert_cmpint ( Json_check_and_get_int ( root, "out_of_range", &checked ), ==, 0 );
  g_assert_false ( checked );
  g_assert_false ( Json_check_and_get_bool ( root, "bool", &checked ) );
  g_assert_true ( checked );
  g_assert_true ( Json_check_and_get_bool ( root, "true", &checked ) );
  g_assert_true ( checked );
  g_assert_cmpfloat ( Json_check_and_get_double ( root, "double", &checked ), ==, 0.0 );
  g_assert_true ( checked );
  g_assert_cmpfloat ( Json_check_and_get_double ( root, "fraction", &checked ), ==, -1.25 );
  g_assert_true ( checked );

  g_assert_cmpstr ( Json_check_and_get_string ( root, "text", NULL ), ==, "bonjour" );
  g_assert_cmpint ( Json_check_and_get_int ( root, "large", NULL ), ==, G_MAXINT );
  g_assert_true ( Json_check_and_get_bool ( root, "true", NULL ) );
  g_assert_cmpfloat ( Json_check_and_get_double ( root, "fraction", NULL ), ==, -1.25 );
  g_assert_null ( Json_check_and_get_string ( root, "missing", NULL ) );
  g_assert_cmpint ( Json_check_and_get_int ( root, "missing", NULL ), ==, 0 );
  g_assert_false ( Json_check_and_get_bool ( root, "missing", NULL ) );
  g_assert_cmpfloat ( Json_check_and_get_double ( root, "missing", NULL ), ==, 0.0 );

  JsonNode *scalar = json_node_new ( JSON_NODE_VALUE );
  json_node_set_int ( scalar, 1 );
  const gboolean invalid[] = { FALSE, FALSE, FALSE, FALSE };
  check_types ( NULL, "int", invalid );
  check_types ( root, NULL, invalid );
  check_types ( scalar, "int", invalid );

  JsonNode *object = json_node_new ( JSON_NODE_OBJECT );
  JsonObject *invalid_object = json_object_new ();
  char invalid_utf8[] = { 'b', 'a', 'd', (char)0xff, '\0' };
  json_object_set_string_member ( invalid_object, "invalid", invalid_utf8 );
  json_node_take_object ( object, invalid_object );
  checked = TRUE;
  g_assert_null ( Json_check_and_get_string ( object, "invalid", &checked ) );
  g_assert_false ( checked );
  g_assert_true ( g_utf8_validate ( "valid utf8", -1, NULL ) );
  json_node_unref ( object );

  json_node_unref ( scalar );
  Json_unref ( root );
}

int main ( int argc, char **argv )
{
  g_test_init ( &argc, &argv, NULL );
  g_test_add_func ( "/json/check-and-get-types", test_json_check_and_get_types );
  return g_test_run ();
}
