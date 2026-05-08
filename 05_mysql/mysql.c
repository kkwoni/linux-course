
#include <string.h>
#include <stdio.h>
#include <mysql/mysql.h>

#define MIAO_DB_SERVER_IP "192.168.191.130"
#define MIAO_DB_SERVER_PORT 3306

#define MIAO_DB_USERNAME "admin"
#define MIAO_DB_PASSWORD "123456"

#define MIAO_DB_DEFAULTDB "MIAO_DB"

#define SQL_INSERT_TBL_USER "INSERT TBL_USER(U_NAME, U_GENDER) VALUE('oochan', 'male');"
#define SQL_SELECT_TBL_USER "SELECT * FROM TBL_USER;"

#define SQL_DELETE_TBL_USER "CALL PROC_DELETE_USER('oochan')"
#define SQL_INSERT_IMG_USER "INSERT TBL_USER(U_NAME, U_GENDER, U_IMG) VALUES('guanyu', 'male', ?);"

#define SQL_SELECT_IMG_USER "SELECT U_IMG FROM TBL_USER WHERE U_NAME='guanyu';"

int miao_mysql_select(MYSQL *handle)
{

    if (mysql_real_query(handle, SQL_SELECT_TBL_USER, strlen(SQL_SELECT_TBL_USER)))
    {
        printf("mysql_real_query: %s\n", mysql_error(handle));
    }

    MYSQL_RES *res = mysql_store_result(handle);
    if (res == NULL)
    {
        printf("mysql_store_result : %s\n", mysql_error(handle));
        return -2;
    }

    int rows = mysql_num_rows(res);
    printf("rows: %d\n", rows);
    int fields = mysql_num_fields(res);
    printf("fields: %d\n", fields);

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)))
    {

        int i = 0;
        for (i = 0; i < fields; i++)
        {
            printf("%s\t", row[i]);
        }
        printf("\n");
    }

    mysql_free_result(res);

    return 0;
}

int read_image(char *filename, char **buffer)
{

    if (filename == NULL || buffer == NULL)
        return -1;

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("fopen failed\n");
        return -2;
    }

    fseek(fp, 0, SEEK_END);
    int length = ftell(fp); // file size
    fseek(fp, 0, SEEK_SET);

    *buffer = (char *)malloc(length);

    int size = fread(*buffer, 1, length, fp);
    if (size != length)
    {
        printf("fread failed: %d\n", size);
        fclose(fp);
        return -3;
    }

    fclose(fp);

    return length;
}

int write_image(char *filename, char *buffer, int length)
{

    if (filename == NULL || buffer == NULL || length <= 0)
        return -1;

    FILE *fp = fopen(filename, "wb+");
    if (fp == NULL)
    {
        printf("fopen failed\n");
        return -2;
    }

    int size = fwrite(buffer, 1, length, fp);
    if (size != length)
    {
        printf("fwrite failed: %d\n", size);
        return -3;
    }

    fclose(fp);

    return size;
}

int mysql_write(MYSQL *handle, char *buffer, int length)
{

    if (handle == NULL || buffer == NULL || length == 0)
        return -1;

    MYSQL_STMT *stmt = mysql_stmt_init(handle);
    int ret = mysql_stmt_prepare(stmt, SQL_INSERT_IMG_USER, strlen(SQL_INSERT_IMG_USER));
    if (ret)
    {
        printf("mysql_stmt_prepare : %s\n", mysql_error(handle));
        return -2;
    }

    MYSQL_BIND param = {0};
    param.buffer_type = MYSQL_TYPE_LONG_BLOB;
    param.buffer = NULL;
    param.is_null = 0;
    param.length = NULL;

    ret = mysql_stmt_bind_param(stmt, &param);
    if (ret)
    {
        printf("mysql_stmt_bind_param : %s\n", mysql_error(handle));
        return -3;
    }

    ret = mysql_stmt_send_long_data(stmt, 0, buffer, length);
    if (ret)
    {
        printf("mysql_stmt_long_data : %s\n", mysql_error(handle));
        return -4;
    }

    ret = mysql_stmt_execute(stmt);
    if (ret)
    {
        printf("mysql_stmt_execute : %s\n", mysql_error(handle));
        return -5;
    }

    ret = mysql_stmt_close(stmt);
    if (ret)
    {
        printf("mysql_stmt_close : %s\n", mysql_error(handle));
        return -6;
    }

    return ret;
}

int mysql_read(MYSQL *handle, char **buffer)
{
    if (handle == NULL || buffer == NULL)
        return -1;

    MYSQL_STMT *stmt = mysql_stmt_init(handle);

    int ret = mysql_stmt_prepare(stmt, SQL_SELECT_IMG_USER, strlen(SQL_SELECT_IMG_USER));
    if (ret)
    {
        printf("mysql_stmt_prepare : %s\n", mysql_error(handle));
        return -2;
    }

    MYSQL_BIND result = {0};

    unsigned long total_length = 0;
    bool is_null = 0;

    result.buffer_type = MYSQL_TYPE_LONG_BLOB;
    result.buffer = NULL;
    result.buffer_length = 0;
    result.length = &total_length;
    result.is_null = &is_null;

    ret = mysql_stmt_bind_result(stmt, &result);
    if (ret)
    {
        printf("mysql_stmt_bind_result : %s\n", mysql_error(handle));
        return -3;
    }

    ret = mysql_stmt_execute(stmt);
    if (ret)
    {
        printf("mysql_stmt_execute : %s\n", mysql_error(handle));
        return -4;
    }

    ret = mysql_stmt_store_result(stmt);
    if (ret)
    {
        printf("mysql_stmt_store_result : %s\n", mysql_error(handle));
        return -5;
    }

    ret = mysql_stmt_fetch(stmt);
    if (ret != 0 && ret != MYSQL_DATA_TRUNCATED)
    {
        printf("mysql_stmt_fetch failed\n");
        return -6;
    }

    if (total_length == 0)
    {
        printf("no data\n");
        return -7;
    }

    *buffer = (char *)malloc(total_length);
    if (*buffer == NULL)
    {
        printf("malloc failed\n");
        return -8;
    }

    result.buffer = *buffer;
    result.buffer_length = total_length;

    ret = mysql_stmt_fetch_column(stmt, &result, 0, 0);
    if (ret)
    {
        printf("mysql_stmt_fetch_column failed\n");
        return -9;
    }

    if (is_null)
    {
        printf("data is NULL\n");
        return -10;
    }

    mysql_stmt_close(stmt);

    return total_length;
}

int main()
{

    MYSQL mysql;

    if (NULL == mysql_init(&mysql))
    {
        printf("mysql_init : %s\n", mysql_error(&mysql));
        return -1;
    }

    if (!mysql_real_connect(&mysql, MIAO_DB_SERVER_IP, MIAO_DB_USERNAME, MIAO_DB_PASSWORD, MIAO_DB_DEFAULTDB,
                            MIAO_DB_SERVER_PORT, NULL, 0))
    {
        printf("mysql_real_connect: %s\n", mysql_error(&mysql));
        return -2;
    }

    printf("case: mysql --> insert \n");

#if 0
    if (mysql_real_query(&mysql, SQL_INSERT_TBL_USER, strlen(SQL_INSERT_TBL_USER)))
    {
        printf("mysql_real_query: %s\n", mysql_error(&mysql));
    }
#endif

    miao_mysql_select(&mysql);

    printf("case: mysql --> delete \n");

#if 0
    if (mysql_real_query(&mysql, SQL_DELETE_TBL_USER, strlen(SQL_DELETE_TBL_USER)))
    {
        printf("mysql_real_query: %s\n", mysql_error(&mysql));
    }
#endif

    miao_mysql_select(&mysql);

    printf("case: mysql --> read image \n");

    char *buffer = NULL;
    int length = read_image("guanyu.jpg", &buffer);
    if (length < 0)
        goto Exit;

    mysql_write(&mysql, buffer, length);

    printf("case: mysql --> read image and write image \n");
    free(buffer);

    buffer = NULL;
    length = mysql_read(&mysql, &buffer);
    write_image("a.jpg", buffer, length);

Exit:
    free(buffer);
    mysql_close(&mysql);

    return 0;
}