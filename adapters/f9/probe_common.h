#include <stdio.h>
/* Each row explicitly declares identity, schema, coordinate and predecessor. */
static void emit(const char *engine,const char *rev,const char *object,const char *channel,const char *unit,const char *kind,const char *cu,const char *route,size_t index,double coord,double value,int parent){
 char id[256],prev[256]="";snprintf(id,sizeof id,"%s:%s:%s:%zu",engine,object,channel,index);if(parent&&index)snprintf(prev,sizeof prev,"%s:%s:%s:%zu",engine,object,channel,index-1);
 printf("%s\t%s\tF9-controlled\t%s\t%s\t%s\t%s\tcontrolled\t%s\t%s\t%s\t%s\t%.17g\t%.17g\tnative\n",engine,rev,object,channel,id,prev,unit,cu,route,kind,coord,value);
}
