/*
 * OSS-Fuzz target for libftxr record type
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

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libftxr.h"

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	const char *version           = NULL;
	libftxr_error_t *error        = NULL;
	libftxr_record_t *record      = NULL;
	char error_message[ 4000 ];

	version = libftxr_get_version();

	if( version == NULL )
	{
		return( 0 );
	}
	if( libftxr_record_initialize(
	     &record,
	     &error ) != 1 )
	{
		if( error != NULL )
		{
			libftxr_error_free(
			 &error );
		}
		return( 0 );
	}
	if( libftxr_record_copy_from_byte_stream(
	     record,
	     data,
	     size,
	     &error ) != 1 )
	{
		if( error != NULL )
		{
			/* Exercise the library error functions
			 */
			libftxr_error_backtrace_fprint(
			 error,
			 stderr );

			libftxr_error_backtrace_sprint(
			 error,
			 error_message,
			 sizeof( error_message ) );

			libftxr_error_fprint(
			 error,
			 stderr );

			libftxr_error_sprint(
			 error,
			 error_message,
			 sizeof( error_message ) );

			libftxr_error_free(
			 &error );
		}
	}
	/* Exercise the copy_from_byte_stream argument validation
	 */
	libftxr_record_copy_from_byte_stream(
	 NULL,
	 data,
	 size,
	 &error );

	libftxr_error_free(
	 &error );

	libftxr_record_copy_from_byte_stream(
	 record,
	 NULL,
	 size,
	 &error );

	libftxr_error_free(
	 &error );

	libftxr_record_copy_from_byte_stream(
	 record,
	 data,
	 0,
	 &error );

	libftxr_error_free(
	 &error );

	/* Exercise the record_initialize argument validation
	 */
	libftxr_record_initialize(
	 NULL,
	 &error );

	libftxr_error_free(
	 &error );

	/* Exercise the record_initialize already set case
	 */
	libftxr_record_initialize(
	 &record,
	 &error );

	libftxr_error_free(
	 &error );

	/* Exercise the record_free argument validation
	 */
	libftxr_record_free(
	 NULL,
	 &error );

	libftxr_error_free(
	 &error );

	/* Clean up
	 */
	libftxr_record_free(
	 &record,
	 &error );

	libftxr_error_free(
	 &error );

	return( 0 );
}

} /* extern "C" */