#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "dequef.h"


int main(void) {
  dequef *D = df_alloc(8,2.0);
  df_push(D,12);
  df_push(D,19);
  df_push(D,15);
  df_push(D,17);
  df_push(D,19);
  df_push(D,14);
  df_inject(D,10); 
  df_inject(D,11);
  df_inject(D,21);
  //float p1 = df_eject(D);
  //float p2 = df_eject(D);


  df_print(D);

}
