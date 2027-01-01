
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


void closeAll()
{
	for ( auto& result : mMariaDBResults ) {
		mysql_free_result( result.second );
	}
	mMariaDBResults.clear();
	unbufferedResults().clear();

	for ( auto& connection : mMariaDBConnections ) {
		mysql_close( connection.second );
	}
	mMariaDBConnections.clear();
}

void closeConnection( int handle )
{
	for ( const auto& unbuffered : unbufferedResults() ) {
		if ( unbuffered.second == handle ) {
			auto& result = mMariaDBResults[unbuffered.first];

			mysql_free_result( result );
			result = nullptr;
		}
	}

	mysql_close( mMariaDBConnections[handle] );
	mMariaDBConnections[handle] = nullptr;
}

int currentRowIndex( const MYSQL_RES* result )
{
	if ( result->data == nullptr ) {
		// unbuffered results don't know their rows
		return 0;
	}

	int index = 0;
	for ( const auto* row = result->data->data; row != nullptr && row != result->data_cursor; row = row->next ) {
		++index;
	}

	return index;
}

MysqlUnbufferedResultMap& unbufferedResults()
{
	static MysqlUnbufferedResultMap results;

	return results;
}


}
