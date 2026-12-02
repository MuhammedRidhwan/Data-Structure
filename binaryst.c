#include<stdio.h>
#include<stdlib.h>
struct node{
int data;
struct node *lchild,*rchild;
};
void main(){
struct node *insert(struct node *,int);
struct node *delete(struct node *,int);
struct node *search(struct node *,int);
void inorder(struct node *);
struct node *root=0; //NULL bst
int opt,data;
do{
printf("\n1.INSERT\n2.SEARCH\n3.INORDER TRAVERSAL\n4.DELETE\n5.EXIT\n");
printf("ENTER YOUR CHOICE: ");
scanf("%d",&opt);
switch(opt){
case 1:
printf("ENTER DATA TO INSERT: ");
scanf("%d",&data);
root=insert(root, data);
break;
case 2:
printf("ENTER DATA TO SEARCH: ");
scanf("%d",&data);
if(search(root,data)!=0)
printf("%d FOUND IN BST\n",data);
else
printf("%d NOT FOUND IN TREE\n",data);
break;
case 3:
if(root == NULL)
printf("TREE IS EMPTY!\n");
else{
printf("INORDER TRAVERSAL: ");
inorder(root);
}
break;
case 4:
if(root==NULL)
printf("TREE IS EMPTY!\n");
else{
printf("ENTER DATA TO DELETE: ");
scanf("%d",&data);
root=delete(root, data);
if(root == NULL)
printf("TREE IS EMPTY!\n");
}
break;
case 5:
exit(0);
}
}while(9);
}

//function to search an item in bst.
struct node *search(struct node *root,int data){
while(root!=0 && root->data!=data)
if(data<root->data)
root=root->lchild;
else
root=root->rchild;
return root;
}

//function to insert  an item in bst.
struct node *insert(struct node *root,int data){
struct node *t,*par=0,*t1;
t=(struct node *)malloc(sizeof(struct node));
t->data=data;
t->lchild=t->rchild=0;
if(root==0)
root=t;
else if(search(root,data)!=0)
printf("%d IS DUPLICATED\n",data);
else{
t1=root;
while(t1!=0){  //to find the location to be insert a data.
par=t1;
if(data<t1->data)
t1=t1->lchild;
else
t1=t1->rchild;
}
if(data<par->data)

//inserting.
par->lchild=t;
else
par->rchild=t;
}
return root;
}

//function to display bst in inorder.
void inorder(struct node *root){
if(root!=0){
inorder(root->lchild);
printf("%d ",root->data);
inorder(root->rchild);}
}

//function to delete an item in bst.
struct node *delete(struct node *root,int data){
struct node *t=root,*par=0,*suc,*sucpar;

//we have to find inorder successor.
while(t!=0 && t->data!=data){
par=t;
if(data<t->data)
t=t->lchild;
else
t=t->rchild;
}
if(t==0)
printf("%d NOT FOUND\n",data);
else{
if(t->lchild==0 && t->rchild==0)//case of leaf node.
{
if(par==0)//root is to be deleted node.
root=0;
else if(data<par->data)
par->lchild=0;
else
par->rchild=0;
}
else if(t->lchild==0 || t->rchild==0) // case of one child.
{
if(par==0)//root is to be deleted.
root=root->lchild==0 ? root->rchild:root->lchild;
else if(data<par->data)
par->lchild=t->lchild==0 ? t->rchild:t->lchild;
else
par->rchild=t->lchild==0 ? t->rchild:t->lchild;
}
else//case of two children.
{
sucpar=t;
suc=t->rchild;
while(suc->lchild!=0)//finding inorder successor.
{
sucpar=suc;
suc=suc->lchild;
}
t->data=suc->data;
//delete inorder succssor.
if(suc->data<sucpar->data)
sucpar->lchild=suc->rchild;
else
sucpar->rchild=suc->rchild;
t=suc;
}
free(t);
}
return root;
}
