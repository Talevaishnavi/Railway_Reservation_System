#ifndef RLYRES_H_INCLUDED
#define RLYRES_H_INCLUDED

struct Train
{
    char train_no[10];
    char from[10];
    char to[10];
    int fac_fare;
    int sac_fare;
};

struct Passenger
{
    char p_name[20];
    char gender;
    char train_no[10];
    char p_class;
    char address[30];
    int age;
    int ticket_no;
    char mobile_no[11];
};
typedef struct Train Train;
typedef struct Passenger Passenger;

int EnterChoice();
void AddTrains();
void ViewTrains();
int BookTicket(Passenger);
int *GetTicketNo(char *);
void ViewTicket(int);
void ViewAllBookings();
void ViewBookings(char *);
int CancelTicket(int);
int CancelTrain(char *);
int CheckTrainNo(char *);
Passenger * GetPassengerDetails();
int LastTicketNo();
int CheckMobNo(char *);
int GetBookedTicketCount(char *,char);
int AcceptTicketNo();
char *AcceptMobileNo();
void ViewAllTickets();
char *AcceptTrainNo();

#endif // RLYRES_H_INCLUDED
