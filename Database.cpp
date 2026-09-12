#include <iostream>
#include <sqlite3.h>

/*
   #Notes: 
*/


/*
   #Doubts: 
*/


sqlite3* db;


void openDatabase(sqlite3* database, const char* file){
    /*
        If database with such name exists then it will connect to that
        or else it will create a database of the same name.
    */

    int opened = sqlite3_open(file, &database);
    if(opened != SQLITE_OK)std::cout << "Database couldn't be opened" << std::endl;
    else{
        std::cout << "Database opened successfully" << std::endl;
        db = database;
    }
}

void createTable(sqlite3* database){
    const char* query = "CREATE TABLE Students("
        "ID INT PRIMARY KEY,"
        "Name VARCHAR(50) NOT NULL,"
        "Phone VARCHAR(10) NOT NULL,"
        "ParentName VARCHAR(50) NOT NULL,"
        "Class INT"
    ")";

    char* errMessage = nullptr;

    int resultCount = sqlite3_exec(
        database, query, NULL, 0, &errMessage
    );

    if(resultCount){
        std::cout << "unable to create table due to: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }else{
        std::cout << "TABLE CREATED" << std::endl;
    }
}

void insertData(sqlite3* database){
    const char* query = "INSERT INTO Students(ID, Name, Phone, ParentName, Class)"
        "VALUES(1, 'Jonita Gandhi', '7290675055', 'Rajesh Gandhi', 12),"
        "(2, 'Arpit Munshi', '6235930049', 'Hema Munshi', 12),"
        "(3, 'Ramen Basu', '8162967002', 'Somen basu', 12)";

    char* errMessage;

    int res = sqlite3_exec(
        database, query, NULL, 0, &errMessage
    );

    if(res == SQLITE_OK){
        std::cout << "Data is entered." << std::endl;
    }else{
        std::cout << "Couldn't add Rows, due to: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
}

void deleteFromTable(sqlite3* database){
    const char* query = "DELETE FROM 'Students' WHERE ID = 5;";
    char* errMessage;

    int res = sqlite3_exec(
        database, query, NULL, 0, &errMessage
    );

    if(res == SQLITE_OK){
        std::cout << "Data is removed" << std::endl;
    }else{
        std::cout << "Couldn't add Rows, due to: " << errMessage << std::endl;
        sqlite3_free(errMessage);
    }
}

void readData1(sqlite3* database){
    const char* query = "SELECT* FROM 'Students';";
    char* errMessage;
    sqlite3_stmt* statement;

    int result = sqlite3_prepare_v2(
        database, query, -1, &statement, NULL
    );

    if(result != SQLITE_OK){
        std::cout << "Can't read the data!! " << sqlite3_errmsg(database) << std::endl;
        return;
    }

    int cols = sqlite3_column_count(statement);
    std::cout << "Number of columns: " << cols << std::endl;

    bool complete = false;

    while (!complete){
        switch (sqlite3_step(statement)){
        case SQLITE_ROW:
            for(int i = 0; i < cols; i++){
                const char* colName = sqlite3_column_name(statement, i);
                const unsigned char* colValue = sqlite3_column_text(statement, i);
                std::cout << colName << ": " << colValue << " ";
            }
            std::cout << std::endl;
            break;
        
        case SQLITE_DONE:
            std::cout << "DONE PRINTING ALL ROWS!"<<std::endl;
            sqlite3_finalize(statement);
            complete = true;
            break;
        
        default:
            break;
        }
    }
    
}

int callBack(void* it, int count, char** values, char** columns){
    for(int i = 0; i < count; i++){
        std::cout << columns[i] << " -> " << values[i] << " ";
    }

    std::cout << std::endl;

    return 0;
}

void readData2(sqlite3* database){
    const char* query = "SELECT * FROM 'Students';";

    char* errorMessage;

    int result = sqlite3_exec(database, query, &callBack, 0, &errorMessage);

    if(result != SQLITE_OK){
        std::cout << "Unable to read data, due to: " << errorMessage << std::endl;
        sqlite3_free(errorMessage);
        return;
    }

    std::cout << "Data printed successfully." << std::endl;
}

int main(int argc, char const* argv[]) {
    const char* fileName = "myDB.db";
    openDatabase(db, fileName);
    // createTable(db);

    // insertData(db);

    // deleteFromTable(db);

    readData2(db);

    int out = sqlite3_close(db); /*
        Close the database after using it
    */

    if(out == 1)std::cout << "Unable to close DB\n"; 
    else std::cout << "Database Closed successfully\n";
    return 0;
}