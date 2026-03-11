#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct wordStat {
    char name[40];
    int count;
};

void count_words(char **words, int n);
void longest_word(char **words, int n);
void most_frequent(char **words, int n);
void average_word_length(char **words, int n);

int main()
{
    char text[500];
    char *token;

    int count = 0;

    char **words = malloc(100 * sizeof(char*));

    printf("Enter a paragraph:\n");
    fgets(text,500,stdin);

    token = strtok(text," ,.\n");

    while(token != NULL)
    {
        words[count] = malloc(strlen(token)+1);
        strcpy(words[count],token);
        count++;

        token = strtok(NULL," ,.\n");
    }

    printf("\nWord array stored at memory address: %p\n", words);

    struct wordStat *stats;
    stats = malloc(count * sizeof(struct wordStat));

    for(int i=0;i<count;i++)
    {
        strcpy(stats[i].name,words[i]);
        stats[i].count = 1;
    }

    count_words(words,count);
    longest_word(words,count);
    most_frequent(words,count);
    average_word_length(words,count);

    free(words);
    free(stats);

    return 0;
}

void count_words(char **words, int n)
{
    printf("Total words: %d\n",n);
}

void longest_word(char **words, int n)
{
    int max = 0;
    char longest[40];

    for(int i=0;i<n;i++)
    {
        if(strlen(words[i]) > max)
        {
            max = strlen(words[i]);
            strcpy(longest,words[i]);
        }
    }

    printf("Longest word: %s\n",longest);
}

void most_frequent(char **words, int n)
{
    int maxCount = 0;
    char mostWord[40];

    for(int i=0;i<n;i++)
    {
        int count = 1;

        for(int j=i+1;j<n;j++)
        {
            if(strcmp(words[i],words[j])==0)
            {
                count++;
            }
        }

        if(count > maxCount)
        {
            maxCount = count;
            strcpy(mostWord,words[i]);
        }
    }

    printf("Most frequent word: %s (%d times)\n",mostWord,maxCount);
}

void average_word_length(char **words, int n)
{
    int total = 0;

    for(int i=0;i<n;i++)
    {
        total += strlen(words[i]);
    }

    printf("Average word length: %.2f\n",(float)total/n);
}
