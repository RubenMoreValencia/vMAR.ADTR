#include <vmar_adtr/consumer.h>
int main(int argc,char **argv){
 if(argc!=2)return 1;
 vmar_adtr_relation_summary s;size_t n;vmar_adtr_status st=vmar_adtr_consumer_network_summary(argv[1],&s,&n);
 if(st){fprintf(stderr,"%s\n",vmar_adtr_status_message(st));return (int)st;}
 printf("archives=%zu nodes=%zu relations=%zu\n",n,s.nodes,s.relations);return 0;
}
