/*
    Name: N.Satya Manikar Raja
    Date:25/03/2026
    Project Title: Inverted Search
    Batch: 25031C
    Admission Number: 25031_144
    Description: This project implements an inverted search engine that allows users to create a database of words and their corresponding file names. 
                 The program provides functionalities to create, display, search, update, and save the database. 
                 The database is implemented using a hash table with separate chaining for collision resolution. 
                 The program also includes input validation to ensure that the user inputs are valid and the files are added to the database successfully.
*/
#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define FAILURE -1
#define SUCCESS 0
#define DUPLICATE -2

typedef struct subnode
{
    int wordcount;
    char filename[20];
    struct subnode *sublink;
}S_node;

typedef struct mainnode
{
    int filecount;
    char word[20];
    S_node *slink;
    struct mainnode *mlink;
}M_node;

typedef struct hash
{
    int index;
    M_node *link;
}hash_t;

typedef struct node
{
    char filename[20];
    struct node *link;
}Flist;

void clear_input_buffer();
int read_and_validate(int argc, char *argv[], Flist **head);
int inseart_last(Flist **head, char *filename);
int create_database(hash_t *arr, Flist *head);
void display_database(hash_t *arr);
void search_database(hash_t *arr);
void save_database(hash_t *arr);
int update_database(hash_t *arr, Flist **head);
#endif