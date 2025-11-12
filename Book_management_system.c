#include <stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Book{
 int bookId;
 char bookName[30];
 char authorName[30];
 char category[30];
 double price;
 float rating;
}Book;


int HardCodedValue(Book*,int);
void addBook(Book*,int);
void displayAllBooks(Book*,int);
void displayHeaders();
void searchBooks(Book*,int);
int searchByBookId(Book* ,int ,int);
int searchByBookName(Book* ,int ,char*);
void showAuthorsBooks(Book* book,int ctr,char* name);
void showCategoryBooks(Book* book,int ctr,char* name);
void display(Book*,int);
void deleteBook(Book*,int,int);
void sortBooks(Book*,int);
void AscSortByBookId(Book*,int);
void DescSortByBookId(Book*,int);
void AscSortByBookPrice(Book*,int);
void DescSortByBookPrice(Book*,int);
void AscSortByBookRating(Book*,int);
void DescSortByBookRating(Book*,int);
void updateBookData(Book*,int);

 void main(){
     int choice,size=8,ctr=0;
     Book* book = (Book*)malloc(sizeof(Book)*size);
     ctr = HardCodedValue(book,ctr);
     do{
          printf("\n1. Add Book\n2. Display All Books\n3. Search Book\n4. Show Author's Books\n5. Show Category's Books\n6. Remove Book\n7. Sort Books\n8. Update Book Data\n0. To exit\nEnter your choice : ");
          scanf("%d",&choice);
          switch(choice)
          {
               case 1:
               {
                   if( ctr!=size){
                      addBook(book,ctr);	
                      ctr++;                    
                   }
                   else{
                    char ch;
                    printf("\nInsufficient Memory!!");
                    printf("\nDo you want to increase memory?(y/n)");
                    fflush(stdin);
                    scanf("%c",&ch);

                    if(ch == 'y'){
                         size = size + 1;
                         book = (Book*)realloc(book,sizeof(Book)*size);
                          addBook(book,ctr);
                          ctr++;  
                    }


                   }
               
                 break;
               }

               case 2:
               {
                    if(ctr==0){
                         printf("\nNo Data Present!!");
                    }
                    else{
                    displayAllBooks(book,ctr);
                    }
                    break;
               }

               case 3:
               {
                    if(ctr==0){
                         printf("\nNo Data Present!!");
                    }
                    else{
                    searchBooks(book,ctr);
                    }
                    break;
               }

               case 4:
               {
                    char name[20];
                    printf("\nEnter Author's Name: ");
                    fflush(stdin);
                    gets(name);
                    showAuthorsBooks(book, ctr,name);
                    break;


               }

               case 5:
               {
                    char name[20];
                    printf("Enter Category: ");
                    fflush(stdin);
                    gets(name);
                    showCategoryBooks(book,ctr,name);
                    break;

               }
               case 6:
               {
                    if(ctr==0){
                         printf("\nNo Data Present!!");
                    }
                    else{
                    int bId;
                    printf("\nEnter Book ID to delete data: ");
                    scanf("%d",&bId);
                    int res = searchByBookId(book,ctr,bId);
                    if(res == -1){
                         printf("\nBook not found...");
                    }
                    else{
                         deleteBook(book,res,ctr);
                         ctr--;
                         printf("\nBook Data Deleted Successfully!!");
                    }
                    }
                    break;
               }

               case 7:
               {
                    sortBooks(book,ctr);
                    break;
               }

               case 8:
               {
                    updateBookData(book,ctr);
                    break;
               }

               case 0:
               {
                 printf("\nThank You!!!");
                 break;
               }

               default:
               {
               printf("\nInvalid Choice...\n");
               }
          }



     }while(choice!=0);
     
}

void addBook(Book* book,int ctr){
     Book b;
     int flag;
     do{
     flag=0;
     printf("\nEnter the book id: ");
     scanf("%d",&b.bookId);
     for(int i=0;i<ctr;i++){
          if(book[i].bookId == b.bookId){
               printf("\nThis Book ID is already exist!!");
                flag = 1;
                break;
          }
          
       }
     }while(flag==1);

     printf("\nEnter the book name: ");
     fflush(stdin);
     gets(b.bookName);    
     printf("\nEnter the author name: ");
     fflush(stdin);
     gets(b.authorName);
     printf("\nEnter the category: ");
     fflush(stdin);
     gets(b.category);
     printf("\nEnter the price: ");
     scanf("%lf",&b.price);
     printf("\nEnter the rating: ");
     scanf("%f",&b.rating);
     book[ctr] = b;

     
}

void displayAllBooks(Book* book,int ctr){
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );
     printf("\n|   Book ID    |        Book Name           |     Author Name        |    Category       |  Price   |Rating|\n" );
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );

     for(int i=0;i<ctr;i++){
     printf("\n| %12d | %27s| %22s | %16s  |  %.2lf  |  %.1f |\n",book[i].bookId,book[i].bookName,book[i].authorName,book[i].category,book[i].price,book[i].rating);
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );

     }
    
}

void searchBooks(Book* book,int ctr){
     int ch;    
     printf("\n1. Search by Book ID \n2. Search by Book Name\nEnter your choice : ");
     scanf("%d",&ch);
     if(ch==1){
          int bId;
          printf("\nEnter the Book ID: ");
          scanf("%d",&bId);
          int res = searchByBookId(book,ctr,bId);
          if(res == -1)
          printf("\nBook not found...");
          else{
                displayHeaders();
                display(book,res);
          }    
     }
     else if(ch==2){
          char name[20];
          printf("Enter the Book Name: ");
          fflush(stdin);
          gets(name);
          int res = searchByBookName(book,ctr,name);
          if(res == -1)
          printf("\nBook not found...");
          else{
               displayHeaders();
               display(book,res);
          }         
     }
     else{
          printf("\nInvalid Choice!!");
     }
}
     
int searchByBookId(Book* book,int ctr,int bId){
     for(int i=0;i<ctr;i++){
          if(book[i].bookId == bId)
          return i;
     }
     return -1;
}

int searchByBookName(Book* book,int ctr,char* name){
     for(int i=0;i<ctr;i++){
        if(strcasecmp(book[i].bookName,name)==0)
        return i;
     }
     return -1;
}

void showAuthorsBooks(Book* book,int ctr,char* name){
     int flag = 0;
     for(int i=0;i<ctr;i++){
          if(strcasecmp(book[i].authorName,name)==0){
               if(flag==0){
                    displayHeaders();
               }
               display(book,i);
               flag = 1;
          }
     }

     if(flag==0){
          printf("\nBook not found...");
     }

     
}

void showCategoryBooks(Book* book,int ctr,char* name){
     int flag=0;
     for(int i=0;i<ctr;i++){
          if(strcasecmp(book[i].category,name)==0){
               if(flag==0){
                    displayHeaders();
               }
               display(book,i);
               flag = 1;
          }
     }
  
     if(flag==0){
         printf("\nBook not found...");
     }
}
void displayHeaders(){
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );
     printf("\n|   Book ID    |        Book Name           |     Author Name        |    Category       |  Price   |Rating|\n" );
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );

}

void display(Book* book,int res){
     printf("\n| %12d | %27s| %22s | %16s  |  %.2lf  |  %.1f |\n",book[res].bookId,book[res].bookName,book[res].authorName,book[res].category,book[res].price,book[res].rating);
     printf("\n+--------------+----------------------------+------------------------+-------------------+----------+------|\n" );
}

void deleteBook(Book* book,int res,int ctr){
     for(int i=res;i<ctr;i++){
          book[i]  = book[i+1];
     }
}

void sortBooks(Book* book,int ctr){
     int cho;
     printf("\n1. Sort by Book Id\n2. Sort by Book Price\n3. Sort by Book Rating\n");
     scanf("%d",&cho);
   
     int ch;
     if(cho>0 && cho<4){
     printf("\n1. Ascending \n2. Descending\nEnter your choice: ");
     scanf("%d",&ch);

     if(cho==1){
          if(ch == 1){
           AscSortByBookId(book,ctr);
          }
          else if(ch==2){
           DescSortByBookId(book,ctr);
          }
          else{
               printf("\nInvalid Choice!!");
          }
     }
     else if(cho==2){
          if(ch == 1){
           AscSortByBookPrice(book,ctr);
          }
          else if(ch==2){
            DescSortByBookPrice(book,ctr);
          }
          else{
               printf("\nInvalid Choice!!");
          }
          
     }
     else if(cho==3){
          if(ch == 1){
            AscSortByBookRating(book,ctr);
          }
          else if(ch==2){
            DescSortByBookRating(book,ctr);
          }
          else{
               printf("\nInvalid Choice!!");
          }

     }
     }
     else{
          printf("\nInvalid Choice!!");
     }
}
void AscSortByBookId(Book* book,int ctr){
    
     for(int i=0;i<ctr;i++){
          for(int j=i+1;j<ctr;j++){
               if(book[i].bookId > book[j].bookId){
                    Book temp = book[j];
                    book[j] = book[i];
                    book[i] = temp;
               }
          }
     }
       

     printf("\nSorted Successfully!!");
     displayAllBooks(book,ctr);


}

void DescSortByBookId(Book* book,int ctr){
     for(int i=0;i<ctr;i++){
          for(int j=i+1;j<ctr;j++){
               if(book[i].bookId <book[j].bookId){
                    Book temp = book[i];
                    book[i] = book[j];
                    book[j] = temp;
               }
          }
     }
     printf("\nSorted Successfully!!");
     
     displayAllBooks(book,ctr);
}
void AscSortByBookPrice(Book* book,int ctr){
        for(int i=0;i<ctr;i++){
              for(int j=i+1;j<ctr;j++){
                    if(book[i].price > book[j].price){
                        Book temp = book[j];
                        book[j] = book[i];
                        book[i] = temp;
                    }
               }
          }
   printf("\nSorted Successfully!!");
     displayAllBooks(book,ctr);

}

void DescSortByBookPrice(Book* book,int ctr){
     for(int i=0;i<ctr;i++){
          for(int j=i+1;j<ctr;j++){
               if(book[i].price < book[j].price){
                    Book temp = book[i];
                    book[i] = book[j];
                    book[j] = temp;
               }
          }
     }
   printf("Sorted Successfully!!");
     displayAllBooks(book,ctr);


}

void AscSortByBookRating(Book* book,int ctr){
     for(int i=0;i<ctr;i++){
          for(int j=i+1;j<ctr;j++){
               if(book[i].rating > book[j].rating){
                    Book temp = book[j];
                    book[j] = book[i];
                    book[i] = temp;
               }
          }
     }
   printf("Sorted Successfully!!");
     displayAllBooks(book,ctr);

}


void DescSortByBookRating(Book* book,int ctr){
     for(int i=0;i<ctr;i++){
          for(int j=i+1;j<ctr;j++){
               if(book[i].rating<book[j].rating){
                    Book temp = book[i];
                    book[i] = book[j];
                    book[j] = temp;
               }
          }
     }
   printf("Sorted Successfully!!");
     displayAllBooks(book,ctr);


}

void updateBookData(Book* book,int ctr)
{
     Book b;
     printf("\nEnter the book id: ");
     scanf("%d",&b.bookId);
     int flag=0;

     for(int i=0;i<ctr;i++){
          if(book[i].bookId == b.bookId){
                flag=1;
                break;
          }
     }

     if(flag==1)
     {
               int choice;
               printf("\nWhat you want to update:");
               printf("\n1. Update by Book Price\n2. Update by Book Rating\n");
               scanf("%d",&choice);

               if(choice==1)
               {
                    printf("\nEnter the book price to update: ");
                    scanf("%lf",&b.price);
                    for(int i=0;i<ctr;i++)
                    {
                         if(book[i].bookId == b.bookId)
                         {
                              book[i].price = b.price;
                              break;
                         }
                    }
          
                    printf("\nUpdated Successfully!!");
                    

               }
               else if(choice==2)
               {
                    
                    printf("\nEnter the book Rating to update: ");
                    scanf("%f",&b.rating);
                     for(int i=0;i<ctr;i++)
                     {
                         if(book[i].bookId == b.bookId)
                         {
                              book[i].rating = b.rating;
                              break;
                         }
                    }
                    printf("\nUpdated Successfully!!");
                    
               }
               else
               {
                    printf("\nInvalid Choice!!");
               }
     }
     else
     {
          printf("\nInvalid Book ID!!");
     }

        

}



 
int HardCodedValue(Book* book,int ctr){
     Book b;
     b.bookId = 103;
     strcpy(b.bookName,"Harry Potter");
     strcpy(b.authorName,"J.K.Rowling");
     strcpy(b.category,"Fantasy");
     b.price = 900.98;
     b.rating = 8.6;
     book[ctr++] = b;


     b.bookId = 432;
     strcpy(b.bookName,"Time Machine");
     strcpy(b.authorName,"H.G.Wells");
     strcpy(b.category,"Science Fiction");
     b.price = 796.5;
     b.rating = 8.9;
     book[ctr++] = b;

     b.bookId = 536;
     strcpy(b.bookName,"Alice in Wonderland");
     strcpy(b.authorName,"Lewis Carrol");
     strcpy(b.category,"Fantasy");
     b.price = 678.8;
     b.rating = 8.0;
     book[ctr++] = b;

     b.bookId = 254;
     strcpy(b.bookName,"The Excorcist");
     strcpy(b.authorName,"William Peter Blatty");
     strcpy(b.category,"Horror");
     b.price = 546.7;
     b.rating = 7.9;
     book[ctr++] = b;

     b.bookId = 742;
     strcpy(b.bookName,"The Da Vinci Code");
     strcpy(b.authorName,"Dan Brown");
     strcpy(b.category,"Mystery Thriller");
     b.price = 890.7 ;
     b.rating = 9.0;
     book[ctr++] = b;

     b.bookId = 456;
     strcpy(b.bookName,"Sapiens");
     strcpy(b.authorName,"Y.N.Harari");
     strcpy(b.category,"Historical");
     b.price = 900.8 ;
     b.rating = 9.2;
     book[ctr++] = b;

     b.bookId = 953;
     strcpy(b.bookName,"Utopia");
     strcpy(b.authorName,"Sir Thomas Moor");
     strcpy(b.category,"Science Fiction");
     b.price = 645.6 ;
     b.rating = 8.6;
     book[ctr++] = b;

     return ctr;
}