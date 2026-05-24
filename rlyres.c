#include<stdio.h>
#include"conio2.h"
#include"rlyres.h"
#include<string.h>
#include<ctype.h>
int EnterChoice()
{
    int choice,i;
    textcolor(YELLOW);
    gotoxy(25,1);
    printf("RAILWAY RESERVATION SYSTEM\n");
    for(i=1;i<=80;i++)
    {
        printf("-");
    }
    printf("\nSelect an option");
    printf("\n1-View Trains");
    printf("\n2-Book Ticket");
    printf("\n3-View Ticket");
    printf("\n4-Search Ticket No");
    printf("\n5-View All Bookings");
    printf("\n6-View Train Bookings");
    printf("\n7-Cancel Ticket");
    printf("\n8-Cancel Train");
    printf("\n9-Quit");
    printf("\n\nEnter choice:");
    scanf("%d",&choice);
    return choice;
}

    void AddTrains()
    {
        Train alltrains[4]={
            {"123","BPL","GWA",2100,1500},
            {"546","BPL","DEL",3500,2240},
            {"345","HBJ","AGR",1500,1135},
            {"896","HBJ","MUM",4500,3380}
        };
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\alltrains.dat","rb");
        if(fp==NULL)
        {
            fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\alltrains.dat","wb");
            fwrite(alltrains,4*sizeof(Train),1,fp);
            printf("File created and saved!\n");
        }
        else
        {
            printf("File already present\n");
        }
        fclose(fp);
    }

    void ViewTrains()
    {
        int i;
        printf("TRAIN NO\tFROM\tTO\tFIRST AC FARE\tSECOND AC FARE\n");
        for(i=1;i<=80;i++)
        {
            printf("-");
        }
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\alltrains.dat","rb");
        Train tr;
        while(fread(&tr,sizeof(tr),1,fp)==1)
        {
            printf("\n%s\t\t%s\t%s\t%d\t\t%d",tr.train_no,tr.from,tr.to,tr.fac_fare,tr.sac_fare);
        }
        printf("\n\n\n\n");
        fclose(fp);
    }
    int CheckTrainNo(char *trainno)
    {
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\alltrains.dat","rb");
        Train tr;
        while(fread(&tr,sizeof(tr),1,fp)==1)
        {
            if(strcmp(tr.train_no,trainno)==0)
            {
                fclose(fp);
                return 1;
            }

        }
        fclose(fp);
        return 0;
    }

    int CheckMobNo(char *p_mob)
    {
        if(strlen(p_mob)!=10)
        {
            return 0;
        }
        while(*p_mob!='\0')
        {
            if(isdigit(*p_mob)==0)
            {
                return 0;
            }
            p_mob++;
        }
        return 1;
    }

    Passenger * GetPassengerDetails()
    {
        clrscr();
        gotoxy(60,1);
        textcolor(LIGHTGREEN);
        printf("Press 0 to exit");
        gotoxy(1,1);
        textcolor(YELLOW);
        static Passenger psn;
        printf("Enter Passenger name:");
        fflush(stdin);
        fgets(psn.p_name,20,stdin);
        char *pos;
        pos=strchr(psn.p_name,'\n');
        *pos='\0';
        if(strcmp(psn.p_name,"0")==0)
        {
            textcolor(LIGHTRED);
            gotoxy(1,25);
            printf("Reservation Cancelled");
            getch();
            textcolor("YELLOW");
            clrscr();
            return NULL;
        }
        int valid;
        printf("Enter gender(M/F):");
        do
        {
            valid=1;
            fflush(stdin);
            scanf("%c",&psn.gender);
            if(psn.gender=='0')
            {
                 textcolor(LIGHTRED);
                 gotoxy(1,25);
                 printf("\t\t\t\t\t\t\t\t");
                 gotoxy(1,25);
                 printf("Reservation Cancelled!");
                 getch();
                 textcolor("YELLOW");
                 clrscr();
                 return NULL;
            }
            if(psn.gender!='M' && psn.gender!='F')
            {
                 textcolor(LIGHTRED);
                 gotoxy(1,25);
                 printf("Error!Gender should be M or F(in uppercase)!");
                 valid=0;
                 getch();
                 gotoxy(19,2);
                 printf(" \b");
                 textcolor(YELLOW);
            }
        }while(valid==0);
        gotoxy(1,25);
        printf("\t\t\t\t\t\t\t\t");
        gotoxy(1,3);
        printf("Enter train number:");
        do
        {
            fflush(stdin);
            scanf("%s",psn.train_no);
            if(strcmp(psn.train_no,"0")==0)
            {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("\t\t\t\t\t\t\t\t");
                gotoxy(1,25);
                printf("Reservation Cancelled");
                getch();
                textcolor("YELLOW");
                clrscr();
                return NULL;
            }
            valid=CheckTrainNo(psn.train_no);
            if(valid==0)
            {
                 textcolor(LIGHTRED);
                 gotoxy(1,25);
                 printf("Error!Invalid train no!");
                 getch();
                 gotoxy(20,3);
                 printf("\t\t\t");
                 gotoxy(20,3);
                 textcolor(YELLOW);
            }

        }while(valid==0);
        gotoxy(1,25);
        printf("\t\t\t\t\t\t\t\t");
        gotoxy(1,4);
        printf("Enter travelling class(First_AC:F,Second_AC:S):");
        do
        {
            valid=1;
            fflush(stdin);
            scanf("%c",&psn.p_class);
            if(psn.p_class=='0')
            {
                 textcolor(LIGHTRED);
                 gotoxy(1,25);
                 printf("\t\t\t\t\t\t\t\t");
                 gotoxy(1,25);
                 printf("Reservation Cancelled!");
                 getch();
                 textcolor("YELLOW");
                 clrscr();
                 return NULL;
            }
            if(psn.p_class!='F' && psn.p_class!='S')
            {
                 textcolor(LIGHTRED);
                 gotoxy(1,25);
                 printf("Error!Travelling class should be F or S!");
                 valid=0;
                 getch();
                 gotoxy(48,4);
                 printf(" \b");
                 textcolor(YELLOW);
            }
        }while(valid==0);
        gotoxy(1,25);
        printf("\t\t\t\t\t\t\t\t");
        gotoxy(1,5);
        printf("Enter address:");
        fflush(stdin);
        fgets(psn.address,20,stdin);
        pos=strchr(psn.address,'\n');
        *pos='\0';
        if(strcmp(psn.address,"0")==0)
        {
            textcolor(LIGHTRED);
            gotoxy(1,25);
            printf("\t\t\t\t\t\t\t\t");
            gotoxy(1,25);
            printf("Reservation Cancelled");
            getch();
            textcolor(YELLOW);
            clrscr();
            return NULL;
        }
        printf("Enter age:");
        do
        {
            valid=1;
            fflush(stdin);
            scanf("%d",&psn.age);
            if(psn.age==0)
            {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("\t\t\t\t\t\t\t\t");
                gotoxy(1,25);
                printf("Reservation Cancelled!");
                getch();
                textcolor("YELLOW");
                clrscr();
                return NULL;
            }
            if(psn.age<0 || psn.age>=126)
            {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("Error!Age should be positive!");
                valid=0;
                getch();
                gotoxy(11,6);
                printf("\t\t\t\t");
                gotoxy(11,6);
                textcolor(YELLOW);
            }
        }while(valid==0);
        gotoxy(1,25);
        printf("\t\t\t\t\t\t\t\t");
        gotoxy(1,7);
        printf("Enter mobile number:");
        do
        {
            fflush(stdin);
            fgets(psn.mobile_no,12,stdin);
            pos=strchr(psn.mobile_no,'\n');
            if(pos!=NULL)
            {
                *pos='\0';
            }
            if(strcmp(psn.mobile_no,"0")==0)
            {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("\t\t\t\t\t\t\t\t");
                gotoxy(1,25);
                printf("Reservation Cancelled!");
                getch();
                textcolor("YELLOW");
                clrscr();
                return NULL;
            }
            valid=CheckMobNo(psn.mobile_no);
            if(valid==0)
            {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("Error!Invalid mobile no!");
                getch();
                gotoxy(21,7);
                printf("\t\t\t\t\t");
                gotoxy(21,7);
                textcolor(YELLOW);
            }
        }while(valid==0);
        return &psn;
    }
    int GetBookedTicketCount(char *train_no,char tc)
    {
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
        if(fp==NULL)
        {
            return 0;
        }
        Passenger pr;
        int count=0;
        while(fread(&pr,sizeof(pr),1,fp)==1)
        {
            if(strcmp(pr.train_no,train_no)==0 && pr.p_class==tc)
            {
                ++count;
            }
        }
        fclose(fp);
        return count;
    }
    int LastTicketNo()
    {
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
        if(fp==NULL)
        {
            return 0;
        }
        Passenger pr;
        fseek(fp,-1L*sizeof(pr),SEEK_END);
        fread(&pr,sizeof(pr),1,fp);
        fclose(fp);
        return pr.ticket_no;
    }

    int BookTicket(Passenger p)
    {
        int ticket_count=GetBookedTicketCount(p.train_no,p.p_class);
        if(ticket_count==2)
        {
            textcolor(LIGHTRED);
            printf("All seats in train no %s in class %c are full",p.train_no,p.p_class);
            return -1;
        }
        int ticket_no=LastTicketNo()+1;
        p.ticket_no=ticket_no;
        FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","ab");
        if(fp==NULL)
        {
            textcolor(LIGHTRED);
            printf("Sorry!File cannot be opened");
            return -1;
        }
        fwrite(&p,sizeof(p),1,fp);
        fclose(fp);
        return ticket_no;
    }

  int AcceptTicketNo(){
  printf("Enter a valid ticket No");
  int valid;
  int ticket_no;
  do
  {
      valid=1;
      scanf("%d",&ticket_no);
      if(ticket_no==0)
      {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("\t\t\t\t\t\t\t\t");
                gotoxy(1,25);
                printf("cancelling input!");
                getch();
                textcolor("YELLOW");
                clrscr();
                return 0;
      }
      if(ticket_no<0)
      {
               textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("Error!Ticket no should be positive!");
                getch();
                gotoxy(24,1);
                printf("\t\t\t\t\t");
                gotoxy(24,1);
                textcolor(YELLOW);
              }
            }while(valid==0);
            return ticket_no;
  }
void ViewTicket(int ticket_no)
{
   int i;
   FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
   if(fp==NULL)
   {
       textcolor(LIGHTRED);
       printf("Sorry file cannot be opened");
       return ;
   }
   Passenger pr;
   int found=0;
   while(fread(&pr,sizeof(pr),1,fp)==1)
   {
       if(pr.ticket_no==ticket_no)
        {
        printf("\nName%s\nGender%c\nTrainNo%s\nClass%c\nAddress%s\nAge%d\nMobile%s\nTicketNo%d\n",pr.p_name,pr.gender,pr.train_no,pr.p_class,pr.address,pr.age,pr.mobile_no,pr.ticket_no);
        found=1;
        break;
        }
   }
   if(!found)
   {
     textcolor(LIGHTRED);
     printf("\nNo details of the ticket no %d found!",ticket_no);
   }
   fclose(fp);

}

char*AcceptMobileNo()
{
    static char mob_no[12];
    char *pos;
    int valid;
    printf("Enter valid mobile number");
    do
    {
       fflush(stdin);
       fgets(mob_no,13,stdin);
       pos=strchr(mob_no,'\n');
       if(pos!=NULL)
        *pos='\0';
      if(strcmp(mob_no,"0")==0)
        {
        textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("\t\t\t\t\t\t\t\t");
                gotoxy(1,25);
                printf("Cancelling input!");
                getch();
                textcolor("YELLOW");
                clrscr();
                return NULL;
        }
      valid=CheckMobNo(mob_no);
      if(valid==0)
      {

               textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("Error!Invalid mobile No");
                getch();
                gotoxy(26,1);
                printf("\t\t\t\t\t");
                gotoxy(26,1);
                textcolor(YELLOW);
      }

    }while(valid==0);
    clrscr();
    return mob_no;

}
int *GetTicketNo(char *p_mob_no)
{
    int count=0;
    FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
    if(fp==NULL)
    {
        textcolor(LIGHTRED);
        printf("Sorry !File cannto be created");
        return NULL;
    }
    Passenger pr;
    while(fread(&pr,sizeof(pr),1,fp)==1)
    {
        if(strcmp(pr.mobile_no,p_mob_no)==0)
        {
            count++;
        }
    }
    if(!count)
    {
        fclose(fp);
        return NULL;
    }
    int *p=(int *)malloc((count+1)*sizeof(int));
    rewind(fp);
    int i=0;
    while(fread(&pr,sizeof(pr),1,fp))
    {
        if(strcmp(pr.mobile_no,p_mob_no)==0)
        {
            *(p+i)=pr.ticket_no;
            i++;
        }
    }
    *(p+i)=-1;
    fclose(fp);
    return p;
}
void ViewAllTickets(char*pmob_no,int *pticket_no)
{
      if(pticket_no==NULL)
      {
          textcolor(LIGHTRED);
          printf("Sorry ! No tickets booked against mobile no %s",pmob_no);
          textcolor(WHITE);
          printf("\n Press any key to go back to main screen");
          textcolor(YELLOW);
          getch();
          return;
      }
      printf("Following are ticket booked for the mobile number %s",pmob_no);
      int i;
      printf("\n\nTicket Numbers\n");
      printf("-------------------------------------------------------------------------------------------------------");
      for( i=0;*(pticket_no+i)!=-1;i++)
      {
          printf("\n%d",*(pticket_no+i));

      }
       textcolor(WHITE);
          printf("\nPress any key to go back to main screen");
          textcolor(YELLOW);
          getch();
          free(pticket_no);


}
char *AcceptTrainNo()
{
    static char train_no[10];
    int valid;
    gotoxy(60,1);
    textcolor(LIGHTGREEN);
    printf("Press 0 to exist");
    gotoxy(1,1);
    textcolor(YELLOW);
    printf("Enter train number:");
    do
    {
      fflush(stdin);
      scanf("%s",train_no);
      if(strcmp(train_no,"0")==0)
      {
         textcolor(LIGHTRED);
         gotoxy(1,25);
         printf("\t\t\t\t\t\t\t\t");
         gotoxy(1,25);
         printf("Cancelling input");
         getch();
        // gotoxy(20,1);
        // printf("\t\t\t\t\t");
        // gotoxy(20,1);
         textcolor(YELLOW);
         clrscr();
         return NULL;

      }
      valid=CheckTrainNo(train_no);
      if(valid==0)
      {
                textcolor(LIGHTRED);
                gotoxy(1,25);
                printf("Error!Invalid Train No!");
                getch();
                gotoxy(20,1);
                printf("\t\t\t\t\t");
                gotoxy(20,1);
                textcolor(YELLOW);
      }

    }
    while(valid==0);
    clrscr();
    return train_no;

}

void ViewBookings(char* train_no)
{
    int found=0;
    FILE *fp=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
        if(fp==NULL)
        {
            textcolor(LIGHTRED);
            printf("Sorry!File cannot be opened");
            return ;
        }
    Passenger pr;
    int i;
    printf("Ticket No\tClass\tName\t\tGender\tAge\tMobileNo\n");
    for(i=1;i<=80;i++)
    {
        printf("-");
    }
    int row=3;
    while(fread(&pr,sizeof(pr),1,fp)==1)
    {
        if(strcmp(pr.train_no,train_no)==0)
        {
            printf("%d\t\t%c\t%s",pr.ticket_no,pr.p_class,pr.p_name);
            gotoxy(41,row);
            printf("%c\t%d\t%s\n",pr.gender,pr.age,pr.mobile_no);
            row++;
            found=1;
        }
    }
    if(!found)
    {
        clrscr();
        textcolor(LIGHTRED);
        printf("\nNo details of booking in  train no %s found",train_no);

    }
    textcolor(WHITE);
    printf("\n\nPress any key to continue!");
    textcolor(YELLOW);
    getch();
    fclose(fp);
}


  int CancelTicket(int ticket_no)
{
    int result;
      FILE *fp1=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat","rb");
      if(fp1==NULL)
      {
          textcolor(LIGHTRED);
          printf("\nNo booking done yet");
          return -1;
      }
      FILE *fp2=fopen("E:\\DATA_FILES_RAILWAY_RESERVATION\\temp.dat","wb");
      Passenger pr;
      int found=0;
      while(fread(&pr,sizeof(pr),1,fp1)==1)
      {
          if(pr.ticket_no==ticket_no){

            found=1;
          }
          else
          {
            fwrite(&pr,sizeof(pr),1,fp2);
          }
      }
      fclose(fp1);
      fclose(fp2);
      if(found==0)
      {
          remove("E:\\DATA_FILES_RAILWAY_RESERVATION\\temp.dat");
      }
      else
      {
         result=remove("E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat");
         if(result!=0)
            return 2;
        result=rename("E:\\DATA_FILES_RAILWAY_RESERVATION\\temp.dat","E:\\DATA_FILES_RAILWAY_RESERVATION\\allbookings.dat");
        if(result!=0)
            return 2;
      }
      return found;
}
