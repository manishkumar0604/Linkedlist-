#include<iostream>
using namespace std;
class node{
    public:
    int data;
    node* next;
    //1-parameter constructor
    node(int value)
    {
        this->data=value;
        this->next=NULL;
    }
    //2-parameter constructor
    node(int value,node*nextNode)
    {
        this->data=value;
        this->next=nextNode;
    }
};
node* insertPosition(node*head,int element,int k)
{
    if(head==NULL)
    {
        if(k==1) return new node(element);
        else return head;
    }
    if(k==1) return new node(element,head);
    int cnt=0;
    node* temp=head;
    while(temp!=NULL)
    {
        cnt++;
        if(cnt==(k-1))
        {
            node* newNode=new node(element,temp->next);
            temp->next=newNode;
            break;
        }
        temp=temp->next;
    }
    return head;

}

int main()
{
    node* head=NULL;
    int arr[]={2,4,6,8,10};

    //insertion at beginning of linked list
    for(int i=0;i<5;i++)
    {
        //if linkedlist is empty
        if(head==NULL)
        {
            head=new node(arr[i]);
        }

        //if linkedlist is not empty
        else
        {
            node* temp=new node(arr[i]);
            temp->next=head;
            head=temp;
        }
    }
    head=insertPosition(head,5,3); //inserting 5 at position 3
    //print linked list
    node* temp=head;
    while(temp!=NULL)
    {
        cout<<temp->data<<" ";
        temp=temp->next;
    }

    return 0;
}
