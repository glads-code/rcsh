#include "rc.h"
#include "y.tab.h"

Here	*here, **ehere;
int	ser;

char	tmp[]="/tmp/here0000.0000";
char	hex[]="0123456789abcdef";

void psubst(Io*, char*);
void pstrs(Io*, Word*);

void hexnum(char *p, int n)
{
	*p++=hex[(n>>12)&0xF];
	*p++=hex[(n>>8)&0xF];
	*p++=hex[(n>>4)&0xF];
	*p=hex[n&0xF];
}

Tree *
heredoc(Tree *tag)
{
	Here *h=new(Here);

	if(tag->type!=WORD)
		yyerror("Bad here tag");
	h->next=0;
	if(here)
		*ehere=h;
	else
		here=h;
	ehere=&h->next;
	h->tag=tag;
	hexnum(&tmp[9], getpid());
	hexnum(&tmp[14], ser++);
	h->name=strdup(tmp);
	return token(tmp, WORD);
}
/*
 * bug: lines longer than NLINE get split -- this can cause spurious
 * missubstitution, or a misrecognized EOF marker.
 */
#define	NLINE	4096
void
readhere(void)
{
	Here *h, *nexth;
	Io *f;
	char *s, *tag;
	int c, subst;
	char line[NLINE+1], msg[128];

	for(h=here;h;h=h->next){
		subst=!h->tag->quoted;
		tag=h->tag->str;
		c=create(h->name, 1, 0666);
		if(c<0) yyerror("can't create here document");
		f=openfd(c);
		s=line;
		pprompt();
		while((c=rchr(runq->cmdfd))!=EOF){
			if(c=='\n' || s==&line[NLINE]){
				*s='\0';
				if(c=='\n' && s!=line && s[-1]=='\r'){
					/*
					 * fin de ligne CRLF : la balise se compare sans le \r ;
					 * le texte ne le perd que si le script est en CRLF
					 */
					s[-1]='\0';
					if(strcmp(line, tag)==0) break;
					if(!crnl) s[-1]='\r';
				}
				else if(strcmp(line, tag)==0) break;
				if(subst) psubst(f, line);
				else pstr(f, line);
				s=line;
				if(c=='\n'){
					pprompt();
					pchr(f, c);
				}
				else *s++=c;
			}
			else *s++=c;
		}
		if(c==EOF){
			/* balise sur une dernière ligne sans saut de ligne : admise */
			if(s!=line && s[-1]=='\r') --s;
			*s='\0';
			if(strcmp(line, tag)!=0){
				snprint(msg, sizeof msg, "end of file before here document tag %s", tag);
				yyerror(msg);
			}
		}
		flush(f);
		closeio(f);
		cleanhere(h->name);
	}
	for(h=here;h;h=nexth){
		nexth=h->next;
		if(nerror) remove(h->name);	/* Xdelhere ne sera pas exécuté */
		free(h);
	}
	here=0;
	doprompt=1;
}

void
psubst(Io *f, char *s)
{
	char *t, *u;
	int savec, n;
	Word *star;

	while(*s){
		if(*s!='$'){
			if(0xa0<=(*s&0xff) && (*s&0xff)<=0xf5){
				pchr(f, *s++);
				if(*s=='\0') break;
			}
			else if(0xf6<=(*s&0xff) && (*s&0xff)<=0xf7){
				pchr(f, *s++);
				if(*s=='\0') break;
				pchr(f, *s++);
				if(*s=='\0') break;
			}
			pchr(f, *s++);
		}
		else{
			t=++s;
			if(*t=='$') pchr(f, *t++);
			else{
				while(*t && idchr(*t)) t++;
				savec=*t;
				*t='\0';
				n=0;
				for(u=s;*u && '0'<=*u && *u<='9';u++) n=n*10+*u-'0';
				if(n && *u=='\0'){
					star=vlook("*")->val;
					if(star && 1<=n && n<=count(star)){
						while(--n) star=star->next;
						pstr(f, star->word);
					}
				}
				else
					pstrs(f, vlook(s)->val);
				*t=savec;
				if(savec=='^') t++;
			}
			s=t;
		}
	}
}

void
pstrs(Io *f, Word *a)
{
	if(a){
		while(a->next && a->next->word){
			pstr(f, a->word);
			pchr(f, ' ');
			a=a->next;
		}
		pstr(f, a->word);
	}
}
