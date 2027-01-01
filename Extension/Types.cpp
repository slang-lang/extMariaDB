
// Header
#include "Types.h"

// Library includes

// Project includes

// Namespace declarations


namespace MariaDB {


MysqlConnectionMap mMariaDBConnections;
int mNumMariaDBConnections = 0;

MysqlResultMap mMariaDBResults;
int mNumMariaDBResults = 0;

MysqlUnbufferedResultMap mMariaDBUnbufferedResults;


void closeAll()
{
	for ( auto& result : mMariaDBResults ) {
		mysql_free_result( result.second );
	}
	mMariaDBResults.clear();
	mMariaDBUnbufferedResults.clear();

	for ( auto& connection : mMariaDBConnections ) {
		mysql_close( connection.second );
	}
	mMariaDBConnections.clear();
}

void closeConnection( int handle )
{
	for ( const auto& unbuffered : mMariaDBUnbufferedResults ) {
		if ( unbuffered.second == handle ) {
			auto& result = mMariaDBResults[unbuffered.first];

			mysql_free_result( result );
			result = nullptr;
		}
	}

	mysql_close( mMariaDBConnections[handle] );
	mMariaDBConnections[handle] = nullptr;
}

int currentRowIndex( MYSQL_RES* result )
{
	if ( result->data == nullptr ) {
		// unbuffered results don't know their rows
		return 0;
	}

	const auto* current = mysql_row_tell( result );

	int index = 0;
	for ( const auto* row = result->data->data; row != nullptr && row != current; row = row->next ) {
		++index;
	}

	return index;
}


}
