#include<stdio.h>
#include"header.h"



int main()
{
	short int choice,seat;
	char ch;
	char user[20],pass[20],date[20];
	int trainnum,seatnumtocancel,log;
	while(1)
	{
	printf("1.Host\n");
	printf("2.User\n");
	printf("enter your choice\n");
	scanf("%d",&log);
	if(log==1)
	{
		if(hostlog())
		{
			addtrain();
		}
		else
			continue;
	}
	else
	{
	while(1){
	int attempt=1;
	printf("enter your choice\n");
	printf("1.signup\n");
	printf("2.signin\n");
	printf("3.exit\n");
	scanf("%hd",&choice);
	if(choice==1)
	{
		while(attempt<=5){
		printf("Username: ");
		scanf("%s",user);
		if(checkuser(user))
		{
		printf("password must be more than 8 characters\na capital, a small letter, a number,\na special character\n");
		printf("password: ");
		scanf("%s",pass);
		if(validate(pass))
		{
                if((checkin(user,pass))==0)
		{
			printf("checkin failed");
		}
		else
		{
			break;
		}
		}
		else
		{
			attempt++;
			printf("create a strong password\naccording to instructions\n");
		}
		}
		}
		if(attempt>5)
		{
			printf("Time Out \n");
			printf("Wait for 5 minutes\n");
		}
	}
	else if(choice==2)
	{
		attempt=1;
		while(attempt<=3){
		printf("Username: ");
		scanf("%s",user);
		printf("Password: ");
		scanf("%s",pass);
		if(searchuser(user,pass))
		{
			printf("login successful\n");
			while(1)
			{
			printf("R/r:To reserve ticket\n");
			printf("C/c:To cancel ticket\n");
			printf("B/b:Booking details\n");
			printf("Q/q:Quit from app\n");
			printf("enter your choice\n");
			scanf(" %c",&ch);

			if((ch=='R')||(ch=='r'))
			{
				printf("enter Train number: ");
				scanf("%d",&trainnum);
				if(searchtrain(trainnum))
				{
				printf("Date of journey: ");
				scanf("%s",date);
				if(validdate(date))
				{
				printf("number of seats for booking: ");
				scanf("%hd",&seat);
				if(passengerpack(seat,trainnum,date))
				{
					printf("booking confirmed\n");
				}
				}
				}
				continue;

				
			}
			else if((ch=='c')||(ch=='C'))
			{
				printf("enter train number: ");
				scanf("%d",&trainnum);
				printf("date of journey: ");
				scanf("%s",date);
				printf("enter seat number to cancel: ");
				scanf("%d",&seatnumtocancel);
				searchremovepassenger(trainnum,date,seatnumtocancel);
				continue;
			}
			else if((ch=='b')||(ch=='B'))
			{
				printf("enter train number: ");
				scanf("%d",&trainnum);
				printf("enter joirney date: ");
				scanf("%s",date);
				printf("enter seat number: ");
				scanf("%hd",&seat);
				searchbooking(trainnum,date,seat);
				continue;
			}
			else if((ch=='q')||(ch=='Q'))
			{
				return 0;
			}
			}

		}
		else
		{
			attempt++;
		}
		}
		if(attempt>3)
		{
			printf("you have reched max attempts\n");
			printf("try again after some time\n");
		}
	}
	
	else if(choice==3)
	{
		break;
	}
	}
	}
	}

	
}

