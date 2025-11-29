#include "adt/adt-list-linier/list-linier.h"
#include <stdio.h>

int main()
{
  List l, l1, l2;
  CreateList(&l);

  ElType val, out, out1;
  printf("Insert 5 elements l\n");
  for (int i = 0; i < 5; i++)
  {
    scanf("%d", &val);
    insertFirst(&l, val);
  }
  CreateList(&l1);
  printf("Insert 3 elements l1\n");
  for (int i = 0; i < 3; i++)
  {
    scanf("%d", &val);
    insertFirst(&l1, val);
  }
  printf("Display l\n");
  displayList(l);
  printf("Display l1\n");
  displayList(l1);
  printf("\n");
  deleteLast(&l, &out);
  displayList(l);
  printf("%d\n", out);
  deleteLast(&l1, &out1);
  displayList(l1);
  printf("%d\n", out1);

  CreateList(&l2);

  l2 = concat(l, l1);
  displayList(l2);

  for (int i = 0; i < 3; i++)
  {
    scanf("%d", &val);
    insertLast(&l2, val);
  }
  displayList(l2);
  printf("\n");
  printf("Insert 35 at length(l2)\n");
  // insertAt(&l2, 35, length(l2));
  // printf("Insert 35 at 0\n");
  // insertAt(&l2, 35, 0);
  // printf("Insert 35 at 2\n");
  // insertAt(&l2, 35, 2);
  displayList(l2);
  printf("\n");
  deleteAt(&l2, 3, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteAt(&l2, 0, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteAt(&l2, length(l2) - 1, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteLast(&l2, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteLast(&l2, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteLast(&l2, &out1);
  displayList(l2);
  printf("%d\n", out1);
  deleteLast(&l2, &out1);
  displayList(l2);
  printf("%d\n", out1);
  printf("\nlength: %d\n", length(l2));
  printf("L2 value : %p\n", l2);
  return 0;
}
