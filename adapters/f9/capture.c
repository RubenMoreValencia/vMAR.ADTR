#include "vmar_adtr/engine_observation.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#define MAX 512
int main(int argc,char **argv){
 if(argc!=4)return 1;
 FILE *in=fopen(argv[1],"rb"),*out=NULL,*tsv=NULL; if(!in)return 1;
 vmar_adtr_engine_sample rows[MAX]={0}; char *data[MAX]={0},*raw[MAX]={0};size_t n=0;int rc=1;char line[4096];vmar_adtr_archive *a=NULL,*b=NULL;
 while(fgets(line,sizeof line,in)){
  size_t len=strlen(line);if(n==MAX||!len||line[len-1]!='\n')goto done;
  raw[n]=malloc(len+1);data[n]=malloc(len+1);if(!raw[n]||!data[n])goto done;memcpy(raw[n],line,len+1);memcpy(data[n],line,len+1);data[n][len-1]=0;
  char *v[15];v[0]=data[n];size_t k=1;for(char *p=data[n];*p;p++)if(*p=='\t'){if(k==15)goto done;*p=0;v[k++]=p+1;}
  if(k!=15)goto done;char *end;errno=0;double coord=strtod(v[12],&end);if(errno||end==v[12]||*end||!isfinite(coord))goto done;errno=0;double value=strtod(v[13],&end);if(errno||end==v[13]||*end||!isfinite(value))goto done;
  vmar_adtr_coordinate_kind kind;if(!strcmp(v[11],"time"))kind=VMAR_ADTR_COORD_TIME;else if(!strcmp(v[11],"iteration"))kind=VMAR_ADTR_COORD_ITERATION;else if(!strcmp(v[11],"revision"))kind=VMAR_ADTR_COORD_REVISION;else goto done;
  rows[n]=(vmar_adtr_engine_sample){v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10],kind,coord,value,raw[n],len};if(strcmp(v[14],"native"))goto done;n++;
 }
 if(ferror(in)||vmar_adtr_engine_archive(rows,n,&a))goto done;
 out=fopen(argv[2],"wb+");if(!out||vmar_adtr_archive_write(a,out)||fflush(out)||fseek(out,0,SEEK_SET)||vmar_adtr_archive_read(out,&b))goto done;
 vmar_adtr_trace_result t;if(vmar_adtr_archive_trace_recovered(a,b,&t))goto done;
 tsv=fopen(argv[3],"wb");if(!tsv||vmar_adtr_trajectory_export(vmar_adtr_archive_trajectory(b),tsv)||fflush(tsv))goto done;
 printf("F9 native capture: %zu samples T=[%.6f,%.6f]\n",n,t.aggregate_lower,t.aggregate_upper);rc=0;
 done:if(out&&fclose(out))rc=1;if(tsv&&fclose(tsv))rc=1;fclose(in);vmar_adtr_archive_release(a);vmar_adtr_archive_release(b);for(size_t i=0;i<MAX;i++){free(data[i]);free(raw[i]);}return rc;
}
