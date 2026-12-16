/*
 * Library debug functions test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ftxr_test_libcerror.h"
#include "ftxr_test_libftxr.h"
#include "ftxr_test_macros.h"
#include "ftxr_test_memory.h"
#include "ftxr_test_unused.h"

#include "../libftxr/libftxr_debug.h"
#include "../libftxr/libftxr_libcnotify.h"
#include "../libftxr/libftxr_libfdatetime.h"
#include "../libftxr/libftxr_libfguid.h"
#include "../libftxr/libftxr_libuna.h"

#if defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

uint8_t ftxr_test_debug_record_data[ 80 ] = {
	0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01,
	0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t ftxr_test_debug_filetime_data[ 8 ] = {
	0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01 };

uint8_t ftxr_test_debug_guid_data[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

uint8_t ftxr_test_debug_utf16_string_data[ 8 ] = {
	't', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00 };

uint8_t ftxr_test_debug_invalid_utf16_string_data[ 2 ] = {
	0x00, 0xd8 };

/* Tests the libftxr_debug_print_filetime_value function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_debug_print_filetime_value(
     void )
{
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FTXR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libftxr_debug_print_filetime_value(
	          "ftxr_test_debug_print_filetime_value",
	          "filetime",
	          ftxr_test_debug_filetime_data,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libftxr_debug_print_filetime_value(
	          "ftxr_test_debug_print_filetime_value",
	          "filetime",
	          NULL,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_filetime_value(
	          "ftxr_test_debug_print_filetime_value",
	          "filetime",
	          ftxr_test_debug_filetime_data,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_filetime_value(
	          "ftxr_test_debug_print_filetime_value",
	          "filetime",
	          ftxr_test_debug_filetime_data,
	          8,
	          0xff,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_filetime_value(
	          "ftxr_test_debug_print_filetime_value",
	          "filetime",
	          ftxr_test_debug_filetime_data,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          0,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FTXR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libftxr_debug_print_filetime_value with malloc failing
		 */
		ftxr_test_malloc_attempts_before_fail = test_number;

		result = libftxr_debug_print_filetime_value(
		          "ftxr_test_debug_print_filetime_value",
		          "filetime",
		          ftxr_test_debug_filetime_data,
		          8,
		          LIBFDATETIME_ENDIAN_LITTLE,
		          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
		          &error );

		if( ftxr_test_malloc_attempts_before_fail != -1 )
		{
			ftxr_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FTXR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FTXR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FTXR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libftxr_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_debug_print_guid_value(
     void )
{
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FTXR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libftxr_debug_print_guid_value(
	          "ftxr_test_debug_print_guid_value",
	          "guid",
	          ftxr_test_debug_guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libftxr_debug_print_guid_value(
	          "ftxr_test_debug_print_guid_value",
	          "guid",
	          NULL,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_guid_value(
	          "ftxr_test_debug_print_guid_value",
	          "guid",
	          ftxr_test_debug_guid_data,
	          8,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_guid_value(
	          "ftxr_test_debug_print_guid_value",
	          "guid",
	          ftxr_test_debug_guid_data,
	          16,
	          0xff,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_guid_value(
	          "ftxr_test_debug_print_guid_value",
	          "guid",
	          ftxr_test_debug_guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          0,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FTXR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libftxr_debug_print_guid_value with malloc failing
		 */
		ftxr_test_malloc_attempts_before_fail = test_number;

		result = libftxr_debug_print_guid_value(
		          "ftxr_test_debug_print_guid_value",
		          "guid",
		          ftxr_test_debug_guid_data,
		          16,
		          LIBFGUID_ENDIAN_LITTLE,
		          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
		          &error );

		if( ftxr_test_malloc_attempts_before_fail != -1 )
		{
			ftxr_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FTXR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FTXR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FTXR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libftxr_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_debug_print_utf16_string_value(
     void )
{
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FTXR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          ftxr_test_debug_utf16_string_data,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          NULL,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          ftxr_test_debug_utf16_string_data,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          ftxr_test_debug_utf16_string_data,
	          8,
	          0xff,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          ftxr_test_debug_utf16_string_data,
	          1,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libftxr_debug_print_utf16_string_value(
	          "ftxr_test_debug_print_utf16_string_value",
	          "string",
	          ftxr_test_debug_invalid_utf16_string_data,
	          2,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FTXR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libftxr_debug_print_utf16_string_value with malloc failing
		 */
		ftxr_test_malloc_attempts_before_fail = test_number;

		result = libftxr_debug_print_utf16_string_value(
		          "ftxr_test_debug_print_utf16_string_value",
		          "string",
		          ftxr_test_debug_utf16_string_data,
		          8,
		          LIBUNA_ENDIAN_LITTLE,
		          &error );

		if( ftxr_test_malloc_attempts_before_fail != -1 )
		{
			ftxr_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FTXR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FTXR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FTXR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests verbose debug output during libftxr_record_copy_from_byte_stream
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_debug_record_verbose(
     void )
{
	libcerror_error_t *error = NULL;
	libftxr_record_t *record = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libftxr_record_initialize(
	          &record,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libcnotify_verbose_set(
	 1 );

	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_debug_record_data,
	          80,
	          &error );

	libcnotify_verbose_set(
	 0 );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libftxr_record_free(
	          &record,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	libcnotify_verbose_set(
	 0 );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libftxr_record_free(
		 &record,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FTXR_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FTXR_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FTXR_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FTXR_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FTXR_TEST_UNREFERENCED_PARAMETER( argc )
	FTXR_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

	FTXR_TEST_RUN(
	 "libftxr_debug_print_filetime_value",
	 ftxr_test_debug_print_filetime_value );

	FTXR_TEST_RUN(
	 "libftxr_debug_print_guid_value",
	 ftxr_test_debug_print_guid_value );

	FTXR_TEST_RUN(
	 "libftxr_debug_print_utf16_string_value",
	 ftxr_test_debug_print_utf16_string_value );

	FTXR_TEST_RUN(
	 "libftxr_debug_record_verbose",
	 ftxr_test_debug_record_verbose );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFTXR_DLL_IMPORT ) */
}
