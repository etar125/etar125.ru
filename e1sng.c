/*
    etar125's screenshot navigation generator - etar125.ru
        DO WHAT THE FUCK YOU WANT TO PUBLIC LICENSE 
                    Version 2, December 2004 

 Copyright (C) 2026 etar125 Admanse <tutrak2@gmail.com>

 Everyone is permitted to copy and distribute verbatim or modified 
 copies of this license document, and changing it is allowed as long 
 as the name is changed. 

            DO WHAT THE FUCK YOU WANT TO PUBLIC LICENSE 
   TERMS AND CONDITIONS FOR COPYING, DISTRIBUTION AND MODIFICATION 

  0. You just DO WHAT THE FUCK YOU WANT TO.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ttread.h>

#define YEARS 10
#define MINYEAR 2025
#define VERSION "0.1.1"

char *months[] =
{ "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь", "Июль", "Август",
  "Сентябрь", "Октябрь", "Ноябрь", "Декабрь" };

struct Screenshot
{ char *filename;
  size_t filenamelen;
  char *desc;
  size_t desclen;
  char *date;
  size_t datelen; };

struct Month
{ struct Screenshot screenshots[128];
  int num, pos; };

struct Year
{ struct Month months[12];
  int num, empty; };

typedef struct Screenshot Screenshot;
typedef struct Month Month;
typedef struct Year Year;

void sng_parsedate(char *s, size_t l, int *year, int *month)
{ char yearstr[5], monthstr[3];
  int num;
  size_t i, strpos;
  
  memset(yearstr, 0, 5);
  memset(monthstr, 0, 3);
  yearstr[4] = '\0';
  monthstr[2] = '\0';
  
  for (i = 0, num = 0, strpos = 0; i < l; i++)
  { if (s[i] == '-')
    { if (num == 1)
      { break; }
      else
      { num++;
        strpos = 0; } }
    else
    { if (num == 0)
      { yearstr[strpos++] = s[i]; }
      else
      { monthstr[strpos++] = s[i]; } } }
  
  *year = atoi(yearstr);
  *month = atoi(monthstr); }

int main(int argc, char **argv)
{ tt_node *nodes = NULL;
  size_t nodescount, filesize, i, j, k;
  char *data = NULL;
  FILE *f = NULL;
  int year = 0, month = 0;
  Year years[YEARS];
  Screenshot cur;
  
  if (argc != 2)
  { printf("etar125's screenshot navigaton generator v"VERSION"\n"
           "Usage: %s /path/to/file.tt\n", argv[0]);
    return 1; }
  
  f = fopen(argv[1], "r");
  if (!f)
  { perror("fopen");
    return 1; }
  fseek(f, 0, SEEK_END);
  filesize = ftell(f);
  rewind(f);
  
  data = malloc(filesize + 1);
  if (!data)
  { perror("malloc");
    fclose(f);
    return 1; }
  fread(data, 1, filesize, f);
  data[filesize] = '\0';
  fclose(f);
  
  if (tt_read(data, filesize, &nodes, &nodescount) != 0)
  { free(data);
    return 1; }
    
  for (i = 0; i < YEARS; i++)
  { for (j = 0; j < 12; j++)
    { years[i].months[j].pos = 0;
      years[i].empty = 1;} }
  
  #define MONTH years[year].months[month]
  
  for (i = 0; i < nodescount; i++)
  { sng_parsedate(nodes[i].values[0], nodes[i].sizes[0], &year, &month);
    year -= MINYEAR;
    month--;
    cur.date = nodes[i].values[0];
    cur.datelen = nodes[i].sizes[0];
    cur.filename = nodes[i].values[1];
    cur.filenamelen = nodes[i].sizes[1];
    cur.desc = nodes[i].values[2];
    cur.desclen = nodes[i].sizes[2];
    MONTH.screenshots[MONTH.pos++] = cur;
    years[year].empty = 0; }
  
  #undef MONTH
  #define MONTH years[i].months[j]
  #define SSHOT MONTH.screenshots[k]
  
  printf("# Скриншоты\n\n?opt hl t\n\n");
  
  for (i = YEARS - 1; i >= 0; i--)
  { if (years[i].empty)
    { if (i == 0)
        { break; }
        else
        { continue; } }
    printf("- [%d](#y%d)\n", i + MINYEAR, i + MINYEAR);
    for (j = 11; j >= 0; j--)
    { if (MONTH.pos == 0)
      { if (j == 0)
        { break; }
        else
        { continue; } }
      printf("  - [%s](#y%dm%d)\n", months[i], i + MINYEAR, i);
      if (j == 0)
      { break; } }
    if (i == 0)
    { break; } }
  printf("\n");
  
  for (i = YEARS - 1; i >= 0; i--)
  { if (years[i].empty)
    { if (i == 0)
        { break; }
        else
        { continue; } }
    printf("?opt id y%d\n# %d\n\n", i + MINYEAR, i + MINYEAR);
    for (j = 11; j >= 0; j--)
    { if (MONTH.pos == 0)
      { if (j == 0)
        { break; }
        else
        { continue; } }
      printf("?opt id y%dm%d\n## %s\n\n", i + MINYEAR, i, months[i]);
      for (k = MONTH.pos - 1; k >= 0; k--)
      { printf("%s %s\n!![img]({{media}}/screenshots/%s.jpg)\n\n",
               SSHOT.desc, SSHOT.date, SSHOT.filename);
        if (k == 0)
        { break; } }
      if (j == 0)
      { break; } }
    if (i == 0)
    { break; } }
  printf("\n");
  
  for (i = 0; i < nodescount; i++)
  { tt_free(nodes[i]); }
  free(data);
  free(nodes);
  return 0; }
