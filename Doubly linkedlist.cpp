#include<iostream>
#include<vector>
using namespace std;

class node{
public:
    int data;
    node* next;
    node* prev;

    node(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }

    node(int val,node* nextNode,node* prevNode)
    {
        this->data = val;
        this->next = nextNode;  
        this->prev = prevNode;
    }
};

node* convertArr2LL(vector<int> &arr)
{
    node* head=new node(arr[0]);
    node* prev=head;
    for(int i=1;i<arr.size();i++)
    {
        node* temp=new node(arr[i],NULL,prev);
        prev->next=temp;
        prev=temp;
    }
    return head;
}

node* deleteHead(node* head)
{
    if(head==NULL || head->next==NULL) return NULL;
    node * prev=head;
    head=head->next;
    head->prev=NULL;
    prev->next=NULL;
    delete prev;
    return head;
}

node * deleteTail(node * head)
{
    if(head==NULL || head->next==NULL) return NULL;
    node* tail=head;
    while(tail->next!=NULL)
    {
        tail=tail->next;
    }
    node * newTail=tail->prev;
    newTail->next=NULL;
    tail->prev=NULL;
    delete tail;
    return head;
}

node * removekthElement(node * head,int k)
{
    if(head==NULL) return NULL;
    int cnt=0;
    node * Knode=head;
    while(Knode!=NULL)
    {
        cnt++;
        if(cnt==k) break;
        Knode=Knode->next;
    }

    node* back=Knode->prev;
    node* front=Knode->next;

    if(back==NULL && front==NULL) return NULL;  //single element case
    else if(back==NULL) return deleteHead(head);//head node case
    else if(front==NULL) return deleteTail(head); //tail node case

    back->next=front;
    front->prev=back;
    Knode->next=NULL;
    Knode->prev=NULL;
    delete Knode;
    return head;

}

void deleteNode(node * temp)
{
    node* prev=temp->prev;
    node* front=temp->next;

    if(front==NULL)
    {
        prev->next=NULL;
        temp->prev=NULL;
        delete temp;
        return;
    }
    prev->next=front;
    front->prev=prev;

    temp->next=temp->prev=NULL;
    delete temp;
}

node* insertBeforeHead(node * head,int val)
{
    node* newHead=new node(val,head,NULL);
    head->prev=newHead;
    return newHead;
}

node * insertBeforTail(node * head,int val)
{
    if(head->next==NULL)
      return insertBeforeHead(head,val);
    node* tail=head;
    while(tail->next!=NULL)
    {
        tail=tail->next;
    }
    node* prev=tail->prev;
    node* newNode=new node(val,tail,prev);
    prev->next=newNode;
    tail->prev=newNode;
    return head;
}

node * insertForKthElement(node *head,int val,int k)
{
    if(k==1) return insertBeforeHead(head,val);
    int cnt=0;
    node * temp=head;
    while(temp!=NULL)
    {
        cnt++;
        if(cnt==k) break;
        temp=temp->next;
    }
    node * prev=temp->next;
    node* newNode=new node(val,temp,prev);
    prev->next=newNode;
    temp->prev=newNode;
    return head;
}

void insertBeforeNode(node* temp,int val)
{
    node * prev=temp->prev;
    node* newNode=new node(val,temp,prev);
    prev->next=newNode;
    temp->prev=newNode;
}

void print(node* head)
{
    while(head!=NULL)
    {
        cout<<head->data<<" ";
        head=head->next;
    }
}

int main()
{
    vector<int> arr={12,5,8,10,9};
    node * head=convertArr2LL(arr);
    // deleteNode(head->next->next); // head can't be deleted using this function
    // head=insertBeforeHead(head,99);
    // head=insertBeforTail(head,77);
    insertBeforeNode(head->next->next,55);
    print(head);
    return 0;
}
