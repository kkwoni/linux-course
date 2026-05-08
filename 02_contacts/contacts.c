#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define NAME_LENGTH 16
#define PHONE_LENGTH 32
#define BUFFER_LENGTH 128
#define MIN_BUFFER_TOKEN 5

#define INFO printf

#define LIST_INSERT(item, list)    \
    do                             \
    {                              \
        (item)->prev = NULL;       \
        (item)->next = (list);     \
        if ((list) != NULL)        \
            (list)->prev = (item); \
        (list) = (item);           \
    } while (0)

#define LIST_REMOVE(item, list)                \
    do                                         \
    {                                          \
        if ((item)->prev != NULL)              \
            (item)->prev->next = (item)->next; \
        if ((item)->next != NULL)              \
            (item)->next->prev = (item)->prev; \
        if ((item) == (list))                  \
            (list) = (item)->next;             \
        (item)->prev = (item)->next = NULL;    \
    } while (0)

enum
{
    OPER_INSERT = 1,
    OPER_PRINT,
    OPER_DELETE,
    OPER_SEARCH,
    OPER_SAVE,
    OPER_LOAD
};

struct person
{
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];

    struct person *next;
    struct person *prev;
};

struct contacts
{

    struct person *people;
    int count;
};

int person_insert(struct person **ppeople, struct person *ps)
{

    if (ps == NULL)
        return -1;

    LIST_INSERT(ps, *ppeople);

    return 0;
}

int person_delete(struct person **ppeople, struct person *ps)
{
    if (ps == NULL)
        return -1;

    LIST_REMOVE(ps, *ppeople);

    return 0;
}

struct person *person_search(struct person *people, const char *name)
{
    struct person *item = NULL;

    for (item = people; item != NULL; item = item->next)
    {
        if (!strcmp(item->name, name))
            break;
    }

    return item;
}

int person_traversal(struct person *people)
{

    struct person *item = NULL;

    for (item = people; item != NULL; item = item->next)
    {
        INFO("name:%s, phone:%s\n", item->name, item->phone);
    }

    return 0;
}

int save_file(struct person *people, const char *filename)
{

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
        return -1;

    struct person *item = NULL;
    for (item = people; item != NULL; item = item->next)
    {
        fprintf(fp, "name: %s, phone: %s\n", item->name, item->phone);
        fflush(fp);
    }

    fclose(fp);

    return 0;
}

int parser_token(char *buffer, int length, char *name, char *phone)
{

    if (buffer == NULL)
        return -1;
    if (length < MIN_BUFFER_TOKEN)
        return -2;

    int i = 0, j = 0, status = 0;
    for (i = 0; buffer[i] != ','; i++)
    {
        if (buffer[i] == ' ')
        {
            status = 1;
        }
        else if (status == 1)
        {
            name[j++] = buffer[i];
        }
    }

    status = 0;
    j = 0;

    for (; i < length; i++)
    {
        if (buffer[i] == ' ')
        {
            status = 1;
        }
        else if (status == 1)
        {
            phone[j++] = buffer[i];
        }
    }

    INFO("file token : %s --> %s\n", name, phone);

    return 0;
}

int load_file(struct person **ppeople, int *count, const char *filename)
{

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
        return -1;

    while (!feof(fp))
    {

        char buffer[BUFFER_LENGTH] = {0};
        fgets(buffer, BUFFER_LENGTH, fp);
        int length = strlen(buffer);
        INFO("length : %d\n", length);

        char name[NAME_LENGTH] = {0};
        char phone[PHONE_LENGTH] = {0};

        if (0 != parser_token(buffer, strlen(buffer), name, phone))
        {
            continue;
        }

        struct person *p = (struct person *)malloc(sizeof(struct person));
        if (p == NULL)
            return -2;

        memcpy(p->name, name, NAME_LENGTH);
        memcpy(p->phone, phone, PHONE_LENGTH);

        person_insert(ppeople, p);

        (*count)++;
    }

    fclose(fp);

    return 0;
}

int insert_entry(struct contacts *cts)
{

    if (cts == NULL)
        return -1;

    struct person *p = (struct person *)malloc(sizeof(struct person));
    if (p == NULL)
        return -2;
    // name

    INFO("Please input name: \n");
    scanf("%s", p->name);
    // phone

    INFO("Please input phone: \n");
    scanf("%s", p->phone);

    // person_insert

    if (0 != person_insert(&cts->people, p))
    {

        free(p);
        return -3;
    }
    cts->count++;
    INFO("Insert successfully!\n");

    return 0;
}

int print_entry(struct contacts *cts)
{
    if (cts == NULL)
        return -1;
    // print

    person_traversal(cts->people);

    return 0;
}

int delete_entry(struct contacts *cts)
{
    if (cts == NULL)
        return -1;

    INFO("Please input name: \n");
    char name[NAME_LENGTH] = {0};
    scanf("%s", name);

    struct person *ps = person_search(cts->people, name);
    if (ps == NULL)
    {
        INFO("Person does not exist.\n");
        return -2;
    }

    // name

    person_delete(&cts->people, ps);
    free(ps);

    return 0;
    // person_delete
}

int search_entry(struct contacts *cts)
{

    if (cts == NULL)
        return -1;

    INFO("Please input name: \n");
    char name[NAME_LENGTH] = {0};
    scanf("%s", name);

    struct person *ps = person_search(cts->people, name);
    if (ps == NULL)
    {
        INFO("Person does not exist.\n");
        return -2;
    }

    // name

    // search

    INFO("name: %s, phone: %s\n", ps->name, ps->phone);

    return 0;
}

int save_entry(struct contacts *cts)
{

    if (cts == NULL)
        return -1;

    INFO("Please input filename to save: \n");
    char filename[NAME_LENGTH] = {0};
    scanf("%s", filename);

    save_file(cts->people, filename);

    return 0;
}

int load_entry(struct contacts *cts)
{

    if (cts == NULL)
        return -1;

    INFO("Please input filename you want to load: \n");
    char filename[NAME_LENGTH] = {0};
    scanf("%s", filename);

    load_file(&cts->people, &cts->count, filename);

    return 0;
}

void menu_info(void)
{

    INFO("\n\n***********************************************\n");
    INFO("******1.Add person\t\t2.Print people***********\n");
    INFO("******3.Del person\t\t4.Search person***********\n");
    INFO("******5.Save to file\t\t6.Load file***********\n");
    INFO("******Other key for existing program***********\n");
    INFO("***********************************************\n");
}

int main()
{

    struct contacts *cts = (struct contacts *)malloc(sizeof(struct contacts));
    if (cts == NULL)
        return -1;

    memset(cts, 0, sizeof(struct contacts));

    while (1)
    {

        menu_info();

        int select = 0;
        scanf("%d", &select);

        switch (select)
        {

        case OPER_INSERT:
            insert_entry(cts);
            break;

        case OPER_PRINT:
            print_entry(cts);
            break;

        case OPER_DELETE:
            delete_entry(cts);
            break;

        case OPER_SEARCH:
            search_entry(cts);
            break;

        case OPER_SAVE:
            save_entry(cts);
            break;

        case OPER_LOAD:
            load_entry(cts);
            break;

        default:
            goto exit;
        }
    }

exit:

    free(cts);

    return 0;
}
