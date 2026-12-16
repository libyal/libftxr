/*
 * Library record type test program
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

uint8_t ftxr_test_record_data1[ 80 ] = {
	0x01, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01,
	0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Tests the libftxr_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_record_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libftxr_record_t *record        = NULL;
	int result                      = 0;

#if defined( HAVE_FTXR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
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

	/* Test error cases
	 */
	result = libftxr_record_initialize(
	          NULL,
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

	record = (libftxr_record_t *) 0x12345678UL;

	result = libftxr_record_initialize(
	          &record,
	          &error );

	record = NULL;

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
		/* Test libftxr_record_initialize with malloc failing
		 */
		ftxr_test_malloc_attempts_before_fail = test_number;

		result = libftxr_record_initialize(
		          &record,
		          &error );

		if( ftxr_test_malloc_attempts_before_fail != -1 )
		{
			ftxr_test_malloc_attempts_before_fail = -1;

			if( record != NULL )
			{
				libftxr_record_free(
				 &record,
				 NULL );
			}
		}
		else
		{
			FTXR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FTXR_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

			FTXR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libftxr_record_initialize with memset failing
		 */
		ftxr_test_memset_attempts_before_fail = test_number;

		result = libftxr_record_initialize(
		          &record,
		          &error );

		if( ftxr_test_memset_attempts_before_fail != -1 )
		{
			ftxr_test_memset_attempts_before_fail = -1;

			if( record != NULL )
			{
				libftxr_record_free(
				 &record,
				 NULL );
			}
		}
		else
		{
			FTXR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FTXR_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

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
	if( record != NULL )
	{
		libftxr_record_free(
		 &record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libftxr_record_free function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	libftxr_record_t *record = NULL;
	int result               = 0;

	/* Test regular cases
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

	/* Test error cases
	 */
	result = libftxr_record_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libftxr_record_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int ftxr_test_record_copy_from_byte_stream(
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

	/* Test regular cases
	 */
	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_record_data1,
	          80,
	          &error );

	FTXR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FTXR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read the data twice to catch issues with previous set values
	 */
	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_record_data1,
	          80,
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
	result = libftxr_record_copy_from_byte_stream(
	          NULL,
	          ftxr_test_record_data1,
	          80,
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

	result = libftxr_record_copy_from_byte_stream(
	          record,
	          NULL,
	          80,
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

	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_record_data1,
	          (size_t) SSIZE_MAX + 1,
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

	/* Byte stream too small
	 */
	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_record_data1,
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

	result = libftxr_record_copy_from_byte_stream(
	          record,
	          ftxr_test_record_data1,
	          79,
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

	FTXR_TEST_RUN(
	 "libftxr_record_initialize",
	 ftxr_test_record_initialize );

	FTXR_TEST_RUN(
	 "libftxr_record_free",
	 ftxr_test_record_free );

	FTXR_TEST_RUN(
	 "libftxr_record_copy_from_byte_stream",
	 ftxr_test_record_copy_from_byte_stream );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

