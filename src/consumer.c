#include "vmar_adtr/consumer.h"
vmar_adtr_status vmar_adtr_consumer_archive_open(const char *path,vmar_adtr_archive **out){
 if(!path||!*path||!out)return VMAR_ADTR_ERR_ARGUMENT;
 FILE *f=fopen(path,"rb");if(!f)return VMAR_ADTR_ERR_NOT_FOUND;
 vmar_adtr_archive *a=NULL;vmar_adtr_status s=vmar_adtr_archive_read(f,&a);
 if(fclose(f)&&!s)s=VMAR_ADTR_ERR_STATE;
 if(s){vmar_adtr_archive_release(a);return s;}*out=a;return s;
}
vmar_adtr_status vmar_adtr_consumer_bundle_open(const char *path,vmar_adtr_network_bundle **out){
 if(!path||!*path||!out)return VMAR_ADTR_ERR_ARGUMENT;
 FILE *f=fopen(path,"rb");if(!f)return VMAR_ADTR_ERR_NOT_FOUND;
 vmar_adtr_network_bundle *b=NULL;vmar_adtr_status s=vmar_adtr_network_bundle_read(f,&b);
 if(fclose(f)&&!s)s=VMAR_ADTR_ERR_STATE;
 if(s){vmar_adtr_network_bundle_release(b);return s;}*out=b;return s;
}
vmar_adtr_status vmar_adtr_consumer_archive_summary(const char *path,const char *recovered_path,vmar_adtr_trajectory_summary *summary,vmar_adtr_trace_result *trace){
 if(!summary||!trace)return VMAR_ADTR_ERR_ARGUMENT;
 vmar_adtr_archive *a=NULL,*b=NULL;vmar_adtr_trajectory_summary q;vmar_adtr_trace_result t;
 vmar_adtr_status s=vmar_adtr_consumer_archive_open(path,&a);
 if(!s&&recovered_path)s=vmar_adtr_consumer_archive_open(recovered_path,&b);
 if(!s)s=vmar_adtr_trajectory_summarize(vmar_adtr_archive_trajectory(a),&q);
 if(!s)s=b?vmar_adtr_archive_trace_recovered(a,b,&t):vmar_adtr_archive_trace(a,&t);
 if(!s){*summary=q;*trace=t;}vmar_adtr_archive_release(b);vmar_adtr_archive_release(a);return s;
}
vmar_adtr_status vmar_adtr_consumer_network_summary(const char *path,vmar_adtr_relation_summary *summary,size_t *archives){
 if(!summary||!archives)return VMAR_ADTR_ERR_ARGUMENT;
 vmar_adtr_network_bundle *b=NULL;vmar_adtr_relation_summary q;
 vmar_adtr_status s=vmar_adtr_consumer_bundle_open(path,&b);
 if(!s)s=vmar_adtr_network_summarize(vmar_adtr_network_bundle_network(b),&q);
 if(!s){*summary=q;*archives=vmar_adtr_network_bundle_count(b);}vmar_adtr_network_bundle_release(b);return s;
}
vmar_adtr_status vmar_adtr_consumer_network_science(const char *path,const char *recovered_path,const vmar_adtr_network_scope *scope,const vmar_adtr_evidence_dimension *ed,const vmar_adtr_evidence_dimension *rm,const double weights[6],vmar_adtr_network_science *out){
 if(!scope||!ed||!rm||!out)return VMAR_ADTR_ERR_ARGUMENT;
 vmar_adtr_network_bundle *b=NULL,*r=NULL;vmar_adtr_network_science q;
 vmar_adtr_status s=vmar_adtr_consumer_bundle_open(path,&b);
 if(!s&&recovered_path)s=vmar_adtr_consumer_bundle_open(recovered_path,&r);
 if(!s)s=r?vmar_adtr_network_science_compute_recovered(b,r,scope,ed,rm,weights,&q):vmar_adtr_network_science_compute(b,scope,ed,rm,weights,&q);
 if(!s){*out=q;}vmar_adtr_network_bundle_release(r);vmar_adtr_network_bundle_release(b);return s;
}
