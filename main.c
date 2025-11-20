
// Projeto de Estruturas de Dados em C
// Código organizado, sem comentários desnecessários e com nomes em português.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// ======================= PILHA =======================
typedef struct NoPilha { int valor; struct NoPilha* prox; } NoPilha;
typedef struct Pilha { NoPilha* topo; } Pilha;

Pilha* criar_pilha(){ Pilha* p = malloc(sizeof(Pilha)); p->topo=NULL; return p; }
void empilhar(Pilha* p,int v){ NoPilha* n=malloc(sizeof(NoPilha)); n->valor=v; n->prox=p->topo; p->topo=n; }
int desempilhar(Pilha* p,int* ok){
    if(!p->topo){ if(ok) *ok=0; return 0; }
    NoPilha* n=p->topo; int v=n->valor;
    p->topo=n->prox; free(n);
    if(ok) *ok=1; return v;
}
int pilha_vazia(Pilha* p){ return p->topo==NULL; }
void liberar_pilha(Pilha* p){ int ok; while(!pilha_vazia(p)) desempilhar(p,&ok); free(p); }

// ======================= FILA =======================
typedef struct NoFila { int valor; struct NoFila* prox; } NoFila;
typedef struct Fila { NoFila* ini; NoFila* fim; } Fila;

Fila* criar_fila(){ Fila* f=malloc(sizeof(Fila)); f->ini=f->fim=NULL; return f; }
void enfileirar(Fila* f,int v){
    NoFila* n=malloc(sizeof(NoFila)); n->valor=v; n->prox=NULL;
    if(!f->fim) f->ini=f->fim=n;
    else { f->fim->prox=n; f->fim=n; }
}
int desenfileirar(Fila* f,int* ok){
    if(!f->ini){ if(ok) *ok=0; return 0; }
    NoFila* n=f->ini; int v=n->valor;
    f->ini=n->prox; if(!f->ini) f->fim=NULL;
    free(n); if(ok) *ok=1; return v;
}
int fila_vazia(Fila* f){ return f->ini==NULL; }
void liberar_fila(Fila* f){ int ok; while(!fila_vazia(f)) desenfileirar(f,&ok); free(f); }

// ======================= LISTA SIMPLES =======================
typedef struct NoLista { int valor; struct NoLista* prox; } NoLista;
typedef struct Lista { NoLista* ini; } Lista;

Lista* criar_lista(){ Lista* l=malloc(sizeof(Lista)); l->ini=NULL; return l; }
void lista_ins_ini(Lista* l,int v){
    NoLista* n=malloc(sizeof(NoLista)); n->valor=v; n->prox=l->ini; l->ini=n;
}
void lista_ins_fim(Lista* l,int v){
    NoLista* n=malloc(sizeof(NoLista)); n->valor=v; n->prox=NULL;
    if(!l->ini){ l->ini=n; return; }
    NoLista* c=l->ini; while(c->prox) c=c->prox; c->prox=n;
}
int lista_buscar(Lista* l,int v){
    for(NoLista* c=l->ini;c;c=c->prox) if(c->valor==v) return 1;
    return 0;
}
void lista_imprimir(Lista* l){
    for(NoLista* c=l->ini;c;c=c->prox) printf("%d -> ", c->valor);
    printf("NULL\n");
}
void liberar_lista(Lista* l){
    NoLista* c=l->ini; while(c){ NoLista* t=c; c=c->prox; free(t); }
    free(l);
}

// ======================= LISTA DUPLA =======================
typedef struct NoDup { int valor; struct NoDup* ant; struct NoDup* prox; } NoDup;
typedef struct ListaDup { NoDup* ini; NoDup* fim; } ListaDup;

ListaDup* criar_lista_dup(){ ListaDup* d=malloc(sizeof(ListaDup)); d->ini=d->fim=NULL; return d; }
void dup_ins_fim(ListaDup* d,int v){
    NoDup* n=malloc(sizeof(NoDup)); n->valor=v; n->prox=NULL; n->ant=d->fim;
    if(d->fim) d->fim->prox=n;
    d->fim=n;
    if(!d->ini) d->ini=n;
}
void dup_ins_ini(ListaDup* d,int v){
    NoDup* n=malloc(sizeof(NoDup)); n->valor=v; n->ant=NULL; n->prox=d->ini;
    if(d->ini) d->ini->ant=n;
    d->ini=n;
    if(!d->fim) d->fim=n;
}
void dup_imprimir_ida(ListaDup* d){
    for(NoDup* c=d->ini;c;c=c->prox) printf("%d <-> ", c->valor);
    printf("NULL\n");
}
void dup_imprimir_volta(ListaDup* d){
    for(NoDup* c=d->fim;c;c=c->ant) printf("%d <-> ", c->valor);
    printf("NULL\n");
}
void liberar_dup(ListaDup* d){
    NoDup* c=d->ini; while(c){ NoDup* t=c; c=c->prox; free(t); }
    free(d);
}

// ======================= ÁRVORE BST =======================
typedef struct NoArv { int chave; struct NoArv* esq; struct NoArv* dir; } NoArv;

NoArv* bst_novo(int k){ NoArv* n=malloc(sizeof(NoArv)); n->chave=k; n->esq=n->dir=NULL; return n; }
NoArv* bst_inserir(NoArv* r,int k){
    if(!r) return bst_novo(k);
    if(k<r->chave) r->esq=bst_inserir(r->esq,k);
    else if(k>r->chave) r->dir=bst_inserir(r->dir,k);
    return r;
}
void bst_inordem(NoArv* r){
    if(!r) return;
    bst_inordem(r->esq); printf("%d ", r->chave); bst_inordem(r->dir);
}
void bst_liberar(NoArv* r){
    if(!r) return; bst_liberar(r->esq); bst_liberar(r->dir); free(r);
}

// ======================= AVL =======================
typedef struct NoAVL { int chave,altura; struct NoAVL* esq; struct NoAVL* dir; } NoAVL;

int avl_alt(NoAVL* n){ return n? n->altura:0; }
int avl_bal(NoAVL* n){ return n? avl_alt(n->esq)-avl_alt(n->dir):0; }

NoAVL* avl_novo(int k){
    NoAVL* n=malloc(sizeof(NoAVL));
    n->chave=k; n->altura=1; n->esq=n->dir=NULL;
    return n;
}

NoAVL* avl_rot_dir(NoAVL* y){
    NoAVL* x=y->esq;
    NoAVL* T2=x->dir;
    x->dir=y; y->esq=T2;
    y->altura=1+ (avl_alt(y->esq)>avl_alt(y->dir)? avl_alt(y->esq):avl_alt(y->dir));
    x->altura=1+ (avl_alt(x->esq)>avl_alt(x->dir)? avl_alt(x->esq):avl_alt(x->dir));
    return x;
}

NoAVL* avl_rot_esq(NoAVL* x){
    NoAVL* y=x->dir;
    NoAVL* T2=y->esq;
    y->esq=x; x->dir=T2;
    x->altura=1+ (avl_alt(x->esq)>avl_alt(x->dir)? avl_alt(x->esq):avl_alt(x->dir));
    y->altura=1+ (avl_alt(y->esq)>avl_alt(y->dir)? avl_alt(y->esq):avl_alt(y->dir));
    return y;
}

NoAVL* avl_inserir(NoAVL* n,int k){
    if(!n) return avl_novo(k);
    if(k<n->chave) n->esq=avl_inserir(n->esq,k);
    else if(k>n->chave) n->dir=avl_inserir(n->dir,k);
    else return n;

    n->altura=1+(avl_alt(n->esq)>avl_alt(n->dir)? avl_alt(n->esq):avl_alt(n->dir));

    int b=avl_bal(n);

    if(b>1 && k < n->esq->chave) return avl_rot_dir(n);
    if(b<-1 && k > n->dir->chave) return avl_rot_esq(n);
    if(b>1 && k > n->esq->chave){ n->esq=avl_rot_esq(n->esq); return avl_rot_dir(n); }
    if(b<-1 && k < n->dir->chave){ n->dir=avl_rot_dir(n->dir); return avl_rot_esq(n); }

    return n;
}

void avl_inordem(NoAVL* r){
    if(!r) return;
    avl_inordem(r->esq); printf("%d ", r->chave); avl_inordem(r->dir);
}
void avl_liberar(NoAVL* r){
    if(!r) return; avl_liberar(r->esq); avl_liberar(r->dir); free(r);
}

// ======================= HASH =======================
typedef struct Par { char* chave; int valor; struct Par* prox; } Par;
typedef struct TabelaHash { int tam; Par** buckets; } TabelaHash;

unsigned long hash_str(const char* s){
    unsigned long h=5381; int c;
    while((c=*s++)) h = (h<<5) + h + c;
    return h;
}
TabelaHash* hash_criar(int tam){
    TabelaHash* h=malloc(sizeof(TabelaHash));
    h->tam=tam;
    h->buckets=calloc(tam,sizeof(Par*));
    return h;
}
void hash_inserir(TabelaHash* h,const char* k,int v){
    unsigned long hv=hash_str(k)%h->tam;
    Par* c=h->buckets[hv];
    while(c){
        if(strcmp(c->chave,k)==0){ c->valor=v; return; }
        c=c->prox;
    }
    Par* n=malloc(sizeof(Par));
    n->chave=strdup(k); n->valor=v;
    n->prox=h->buckets[hv];
    h->buckets[hv]=n;
}
int hash_buscar(TabelaHash* h,const char* k,int* ok){
    unsigned long hv=hash_str(k)%h->tam;
    Par* c=h->buckets[hv];
    while(c){
        if(strcmp(c->chave,k)==0){ if(ok) *ok=1; return c->valor; }
        c=c->prox;
    }
    if(ok) *ok=0;
    return 0;
}
void hash_liberar(TabelaHash* h){
    for(int i=0;i<h->tam;i++){
        Par* c=h->buckets[i];
        while(c){
            Par* t=c; c=c->prox;
            free(t->chave); free(t);
        }
    }
    free(h->buckets); free(h);
}

// ======================= MAIN =======================
int main(void){

    printf("=== PILHA ===\n");
    Pilha* p = criar_pilha();
    empilhar(p,10); empilhar(p,20); empilhar(p,30);
    int ok;
    while(!pilha_vazia(p)) printf("pop -> %d\n", desempilhar(p,&ok));
    liberar_pilha(p);

    printf("\n=== FILA ===\n");
    Fila* f = criar_fila();
    enfileirar(f,100); enfileirar(f,200); enfileirar(f,300);
    while(!fila_vazia(f)) printf("dequeue -> %d\n", desenfileirar(f,&ok));
    liberar_fila(f);

    printf("\n=== LISTA SIMPLES ===\n");
    Lista* l = criar_lista();
    lista_ins_fim(l,1); lista_ins_fim(l,2); lista_ins_ini(l,0);
    lista_imprimir(l);
    printf("buscar 2? %d\n", lista_buscar(l,2));
    liberar_lista(l);

    printf("\n=== LISTA DUPLA ===\n");
    ListaDup* ld = criar_lista_dup();
    dup_ins_fim(ld,5); dup_ins_ini(ld,3); dup_ins_fim(ld,7);
    dup_imprimir_ida(ld);
    dup_imprimir_volta(ld);
    liberar_dup(ld);

    printf("\n=== BST ===\n");
    NoArv* t=NULL;
    t=bst_inserir(t,8); t=bst_inserir(t,3); t=bst_inserir(t,10);
    t=bst_inserir(t,1); t=bst_inserir(t,6);
    bst_inordem(t); printf("\n");
    bst_liberar(t);

    printf("\n=== AVL ===\n");
    NoAVL* av=NULL;
    av=avl_inserir(av,30);
    av=avl_inserir(av,20);
    av=avl_inserir(av,40);
    av=avl_inserir(av,10);
    avl_inordem(av); printf("\n");
    avl_liberar(av);

    printf("\n=== HASH ===\n");
    TabelaHash* h = hash_criar(10);
    hash_inserir(h,"um",1);
    hash_inserir(h,"dois",2);
    hash_inserir(h,"tres",3);
    printf("buscar 'dois' = %d\n", hash_buscar(h,"dois",&ok));
    hash_liberar(h);

    return 0;
}
