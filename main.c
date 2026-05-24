#include <stdio.h>
#include <stdlib.h>
#include"rlyres.h"
#include"conio2.h"


int main()
{
    int choice,ticket_no,result;
    char *pmob_no,*ptrain_no;
    int *pticket_no;
    Passenger *ptr;
    AddTrains();
    while(1)
    {

        choice=EnterChoice();
        if(choice==9)
            exit(0);
        switch(choice)
        {
            case 1:
                {
                    ViewTrains();
                    getch();
                    clrscr();
                    break;
                }
            case 2:
                {
                    //BookTicket();
                    ptr=GetPassengerDetails();
                    clrscr();
                    if(ptr!=NULL)
                    {
                        ticket_no=BookTicket(*ptr);
                        if(ticket_no==-1)
                        {
                            textcolor(LIGHTRED);
                            printf("Booking failed!!");
                        }
                        else
                        {
                            textcolor(LIGHTGREEN);
                            printf("Ticket successfully booked\nYour ticket no is %d",ticket_no);
                        }
                        textcolor(WHITE);
                        printf("\nPress any key to go back to the main screen");
                        getch();
                        clrscr();

                    }
                    break;
                }
            case 3:
                {
                    clrscr();
                    ticket_no=AcceptTicketNo();
                    if(ticket_no!=0)
                    ViewTicket(ticket_no);
                    textcolor(WHITE);
                    printf("\n press any key to go back to the main scree");
                    getch();
                    clrscr();
                    break;
                }
            case 4:
                {
                   clrscr();
                   pmob_no=AcceptMobileNo();
                   if(pmob_no!=NULL)
                   {
                       pticket_no=GetTicketNo(pmob_no);
                       ViewAllTickets(pmob_no,pticket_no);
                   }
                   clrscr();
                    break;
                }
            case 5:
                {
                    //ViewAllBookings();
                    break;
                }
            case 6:
                {
                    clrscr();
                    ptrain_no=AcceptTrainNo();
                    if(ptrain_no!=NULL)
                    ViewBookings(ptrain_no);
                    clrscr();
                    break;
                }
            case 7:
                {
                   clrscr();
                   ticket_no=AcceptTicketNo();
                   if(ticket_no!=0)
                   {
                     result=CancelTicket(ticket_no);
                     if(result==0)
                     {
                         textcolor(LIGHTRED);
                         printf("Sorry No tickets booked against ticket no %d",ticket_no);
                     }
                     else if(result==1)
                     {
                         textcolor(LIGHTGREEN);
                         printf("Ticket no %d sucessfully cancelled",ticket_no);
                     }
                     else if(result==2)
                     {
                         textcolor(LIGHTRED);
                         printf("Sorry !Error in cancelling the ticket");
                     }
                     textcolor(WHITE);
                    printf("\n\npress any key to go back to the main screen");
                   }
                   getch();
                   clrscr();
                  break;
                }
            case 8:
                {
                    //CancelTrain();
                    break;
                }
            default:
                {
                    textcolor(LIGHTRED);
                    printf("Wrong Choice!Try Again\n");
                    getch();
                    clrscr();
                }

        }
    }
    return 0;
}
