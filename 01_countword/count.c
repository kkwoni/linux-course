

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define OUT 0
#define IN 1

#define INIT OUT

struct WordItem
{
    char word[100];
    int count;
};

int splite(char c)
{
    if ((' ' == c) || ('\n' == c) || ('\t' == c) ||
        ('\"' == c) || ('\'' == c) || ('+' == c) ||
        (',' == c) || ';' == c || '.' == c || '!' == c)
        return 1;
    else
        return 0;
}

int count_word(char *filename)
{

    int status = INIT;
    int word = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
        return -1;

    char c;
    while ((c = fgetc(fp)) != EOF)
    {

        if (splite(c))
        { //
            status = OUT;
        }
        else if (OUT == status)
        {
            status = IN;
            word++;
        }
    }

    return word;
}

int find_word(struct WordItem words[], int size, char target[])
{

    for (int i = 0; i < size; i++)
    {

        if (strcmp(words[i].word, target) == 0)
            return i;
    }

    return -1;
}

int statistics(char *filename)
{
    struct WordItem words[1000];
    int size;
    int c;
    char buf[100];
    int idx = 0;
    int pos;

    FILE *fp = fopen(filename, "r");

    while ((c = fgetc(fp)) != EOF)
    {
        if (!splite(c))
        {
            buf[idx++] = c;
        }
        else
        {
            if (idx > 0)
            {
                buf[idx] = '\0';
                if ((pos = find_word(words, size, buf)) != -1)
                {
                    words[pos].count++;
                }
                else
                {
                    strcpy(words[size].word, buf);
                    words[size].count = 1;
                    size++;
                }
                idx = 0;
            }
        }
    }

    if (idx > 0)
    {
        buf[idx] = '\0';
        if ((pos = find_word(words, size, buf)) != -1)
        {
            words[pos].count++;
        }
        else
        {
            strcpy(words[size].word, buf);
            words[size].count = 1;
            size++;
        }
        idx = 0;
    }

    int i;
    for (i = 0; i < size; i++)
    {
        printf("%s:%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[])
{

    if (argc < 2)
        return -1;

    statistics(argv[1]);
}
