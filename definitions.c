#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include"header.h"
#include<time.h>

int currseatnum,availableseat,total_seats;

int check_canceled(int seat,int trainnum,char *date)
{
	FILE *fp=NULL;
	struct passenger *newnode=NULL,*head=NULL,*temp=NULL;
	fp=fopen("passenger.txt","r");
	if(fp==NULL)
	{
		printf("file not found\n");
		return 0;
	}

	while(1)
	{
		newnode= calloc(1,sizeof(struct passenger));
		if(newnode==NULL)
		{
			printf("memory allocation failed\n");
			return 0;
		}
		else
		{
			if(fscanf(fp,"%d %s %d %s %d %s",&newnode->trainnumber,
				newnode->date,&newnode->seatnum,
				newnode->passengername,
				&newnode->age,
				newnode->gender)!=6)
			{
				free(newnode);
				break;
			}
			newnode->next=NULL;
		}
		if(head==NULL)
		{
			head=newnode;
		}
		else
		{
			temp=head;
			while(temp->next != NULL)
			{
				temp=temp->next;
			}
			temp->next=newnode;
		}
	}
	fclose(fp);

	temp=head;
	fp=fopen("passenger.txt","a");
	if(fp==NULL)
	{
		printf("file not found\n");
		return 0;
	}
	struct passenger *phead=NULL,*ptemp=NULL,*pnewnode=NULL;

	while(temp!=NULL)
	{
		int count=1;
		if(temp->seatnum!=count)
		{
			if(seat==0)
			{
				break;
			}
			else
			{
			pnewnode->trainnumber=trainnum;
			pnewnode->seatnum=count;
			printf("passenger name: ");
			scanf("%s",pnewnode->passengername);
			printf("age: ");
			scanf("%d",&pnewnode->age);
			printf("gender: ");
			scanf("%s",pnewnode->gender);
			pnewnode->next=NULL;

			if(phead==NULL)
			{
				phead=pnewnode;
			}
			else{
				ptemp=phead;
				while(ptemp->next!=NULL)
				{
					ptemp=ptemp->next;
				}
				ptemp->next=pnewnode;
			}
			fprintf(fp,"%d %s %d %s %d %s\n",trainnum,date,pnewnode->seatnum,
			pnewnode->passengername,
			pnewnode->age,
			pnewnode->gender);

			seat--;
			}
		}
		count++;
		temp=temp->next;
	}
	head=temp;
	while(temp!=NULL)
	{
		struct passenger *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;
	phead=ptemp;
	while(ptemp!=NULL)
	{
		struct passenger *next=ptemp->next;
		free(ptemp);
		ptemp=next;
	}
	phead=NULL;
	return seat;
}

			




int addtrain()
{
	FILE *fp=NULL;
	fp=fopen("traininfo.txt","a");
	if(fp==NULL)
	{
		printf("file not found\n");
		return 0;
	}
	struct train *node=NULL;
	node=malloc(1*sizeof(struct train));
	if(node==NULL)
	{
		printf("memory allocation failed\n");
		return 0;
	}
	printf("enter train number\n");
	scanf("%d",&node->trainnumber);
	printf("enter train name\n");
	scanf("%s",node->trainname);
	printf("enter source\n");
	scanf("%s",node->source);
	printf("enter destination\n");
	scanf("%s",node->destination);
	printf("enter total seats\n");
	scanf("%d",&node->totalseats);
	printf("enter waiting list\n");
	scanf("%d",&node->waiting_list);
	printf("enter current booking seat no\n");
	scanf("%d",&node->current_booking_seat_no);
	node->next=NULL;

	fprintf(fp,"%d %s %s %s %d %d %d",node->trainnumber,
			node->trainname,
			node->source,
			node->destination,
			node->totalseats,
			node->waiting_list,
			node->current_booking_seat_no);

	fclose(fp);
}



int hostlog()
{
	char user[20],pass[20];
	printf("enter username\n");
	scanf("%s",user);
	printf("enter password\n");
	scanf("%s",pass);
	FILE *fp=NULL;
	fp=fopen("host.txt","r");
	if(fp==NULL)
	{
		printf("file not found\n");
		return 0;
	}
	struct host *newnode=NULL,*temp=NULL,*head=NULL;
	while(1)
	{
		newnode=calloc(1,sizeof(struct host));
		if(newnode==NULL)
		{
			printf("memory allocation failed\n");
			return 0;
		}
		else
		{
			if(fscanf(fp,"%s %s",newnode->username,newnode->password)!=2)
			{
				free(newnode);
				break;
			}
			newnode->next=NULL;

		}

		if(head==NULL)
		{
			head=newnode;
		}
		else
		{
			temp=head;
			while(temp->next!=NULL)
			{
				temp=temp->next;
			}
			temp->next=newnode;
		}
	}
	fclose(fp);

	temp=head;

	while(temp!=NULL)
	{
		if(strcmp(user,temp->username)==0)
		{
			if(strcmp(pass,temp->password)==0)
			{
			printf("login successful\n");
			return 1;
			}
		}
		else
		{
			printf("login failed\n");
			printf("invalid user/password\n");
			return 0;
		}
		temp=temp->next;
	}

	head=temp;
	while(temp!=NULL)
	{
		struct host *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;
}
		



int validdate(char *date)
{
	int dd,mm,yy,n=0;

	if(sscanf(date,"%d-%d-%d%n",&dd,&mm,&yy,&n)!=3 || date[n] != '\0')
	{
		printf("invalid date format\n");
		return 0;
	}

	if(yy<100)
	{
		yy+=2000;
	}

	time_t now= time(NULL);
	struct tm *sys= localtime(&now);

	if(sys==NULL)
	{
		return 0;
	}

	struct tm today= *sys;

	int cy=today.tm_year +1900;
	int cm=today.tm_mon +1;
	int cd=today.tm_mday;

	if(mm<1||mm>12||dd<1||dd>31)
	{
		printf("invalid date \n");
		return 0;
	}

	struct tm entered={0};
	entered.tm_mday=dd;
	entered.tm_mon=mm-1;
	entered.tm_year= yy-1900;
	entered.tm_isdst=-1;

	if(mktime(&entered)==(time_t)-1||
	entered.tm_mday!=dd||
	entered.tm_mon!=mm-1||
	entered.tm_year!=yy-1900)
	{
		printf("invalid calender date\n");
		return 0;
	}

	today.tm_hour=12;
	today.tm_min=0;
	today.tm_sec=0;
	today.tm_mday+=3;
	today.tm_isdst=-1;

	if(mktime(&today)==(time_t)-1)
		return 0;

	int maxy=today.tm_year +1900;
	int maxm=today.tm_mon+1;
	int maxd=today.tm_mday;

	int entered_key=yy * 10000+mm*100+dd;
	int current_key= cy *10000+cm*100+cd;
	int max_key=maxy *10000+maxm*100+maxd;

	if(entered_key <current_key || entered_key >max_key)
	{
		printf("choose a date from today through the next 3 days\n");
		return 0;
	}
	printf("valid journey date\n");
	return 1;
}
	

int searchbooking(int trainnum,char *date,short int seat)
{
	struct passenger *head=NULL,*temp=NULL,*newnode=NULL;
	FILE *fp=NULL;
	fp=fopen("passenger.txt","r");
	if(fp==NULL)
	{
		printf("file not found\n");
		return 0;
	}
	while(1)
	{
		newnode=calloc(1,sizeof(struct passenger));
		if(newnode==NULL)
		{
			printf("memory allocation failed\n");
			return 0;
		}
		else
		{
			if(fscanf(fp,"%d %s %d %s %d %s",&newnode->trainnumber,
				newnode->date,&newnode->seatnum,
				newnode->passengername,
				&newnode->age,
				newnode->gender)!=6)
			{
				free(newnode);
				break;
			}
			newnode->next=NULL;
		}

			if(head==NULL)
			{
				head=newnode;
			}
			else
			{
				temp=head;
				while(temp->next!=NULL)
				{
					temp=temp->next;
				}
				temp->next=newnode;
			}
	}
	fclose(fp);

		temp=head;
		while(temp!=NULL)
		{
			if((temp->trainnumber==trainnum) && 
				(strcmp(temp->date,date)==0) && 
					(temp->seatnum==seat))
			{
				printf("passenger details are\n");
				printf("train number: %d\n",temp->trainnumber);
				printf("date of journey: %s\n",temp->date);
				printf("seat number: %d\n",temp->seatnum);
				printf("passenger name: %s\n",temp->passengername);
				printf("age: %d\n",temp->age);
				printf("gender: %s\n",temp->gender);
				temp=head;
				while(temp!=NULL)
				{
					struct passenger *next=temp->next;
					free(temp);
					temp=next;
				}
				head=NULL;
				return 1;
			}
			temp=temp->next;
			
		}
        printf("passenger not found\n");
	temp=head;
	while(temp!=NULL)
	{
		struct passenger *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;

	return 0;
}



int searchremovepassenger(int trainnum,char *date,int seat)
{
	FILE *fp=NULL;
	fp=fopen("passenger.txt","r");
	if(fp==NULL)
	{
		printf("file not found");
		return 0;
	}
	struct passenger *head=NULL,*newnode=NULL,*temp=NULL;
	while(1)
	{
		newnode=calloc(1,sizeof(struct passenger));
		if(newnode==NULL)
		{
			printf("memory allocation failed");
			return 0;
		}
		else
		{
		if(fscanf(fp,"%d %s %d %s %d %s",&newnode->trainnumber,newnode->date,&newnode->seatnum,
				newnode->passengername,
				&newnode->age,
				newnode->gender)!=6)
		{
			free(newnode);
			break;
		}
		newnode->next=NULL;
		}
		if(head==NULL)
		{
			head=newnode;
		}
		else
		{
			temp=head;
			while(temp->next!=NULL)
			{
				temp=temp->next;
			}
			temp->next=newnode;
		}
	}
	fclose(fp);
	
	struct passenger *prev=NULL;
	temp=head;
	while(temp!=NULL)
	{
		if(temp->trainnumber==trainnum)
		{
			if((strcmp(temp->date,date))==0)
			{
				if(temp->seatnum==seat)
				{
					if(prev==NULL)
					{
						head=temp->next;
						free(temp);
						printf("deletion successful\n");
						break;
					}

					prev->next=temp->next;
					free(temp);
					printf("deletion successful\n");
					break;
				}
			}
		}
		prev=head;
		temp=temp->next;
	}
	if(temp==NULL)
	{
		printf("deletion failed\n");
	}


	FILE *wf=NULL;
	wf=fopen("passenger.txt","w");
	if(wf==NULL)
	{
		printf("file not found");
		return 0;
	}

	temp=head;
	while(temp!=NULL)
	{
		fprintf(wf,"%d %s %d %s %d %s\n",temp->trainnumber,temp->date,temp->seatnum,
				temp->passengername,
				temp->age,
				temp->gender);
		temp=temp->next;
	}
	fclose(wf);
	temp=head;
	while(temp!=NULL)
	{
		struct passenger *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;


}



int passengerpack(int seat,int trainnum,char *date)
{
	availableseat=total_seats-currseatnum;
	char str[30];
	int i=1;
	FILE *fp=NULL;
	fp=fopen("passenger.txt","a");
	struct passenger *pnewnode=NULL,*ptemp=NULL,*phead=NULL;
	printf("available seats %d\n",availableseat);
	if(availableseat>0)
	{
		if(availableseat<seat)
		{
			seat=availableseat;
			printf("only %d seats are available\n",seat+1);
		}
	printf("enter passenger details\n");
	
	while(seat)
	{
		printf("passenger %d:",i);
		i++;
		pnewnode=calloc(1,sizeof(struct passenger));
		if(pnewnode==NULL)
		{
			printf("memory allocation for passenger failed\n");
			return 0;
		}
		pnewnode->trainnumber=trainnum;
		pnewnode->seatnum=currseatnum;
		printf("passenger name: ");
		scanf("%s",pnewnode->passengername);
		printf("age: ");
		scanf("%d",&pnewnode->age);
		printf("gender: ");
		scanf("%s",pnewnode->gender);
		pnewnode->next=NULL;

		if(phead==NULL)
		{
			phead=pnewnode;
		}
		else{
			ptemp=phead;
			while(ptemp->next!=NULL)
			{
				ptemp=ptemp->next;
			}
			ptemp->next=pnewnode;
		}
		seat--;
		currseatnum++;
		availableseat--;
		fprintf(fp,"%d %s %d %s %d %s\n",trainnum,date,pnewnode->seatnum,
				pnewnode->passengername,
				pnewnode->age,
				pnewnode->gender);


	}
	fclose(fp);
	ptemp=phead;
	while(ptemp!=NULL)
	{
		struct passenger *next=ptemp->next;
		free(ptemp);
		ptemp=next;
	}
	phead=NULL;

	
	
	struct train *head=NULL,*newnode=NULL,*temp=NULL;
	FILE *tp=NULL;
	tp=fopen("traininfo.txt","r+");
	if(tp==NULL)
	{
		printf("file not found");
		return 0;
	}

	while(1)
	{
		newnode=calloc(1,sizeof(struct train));
		if(newnode==NULL)
		{
		printf("memory allocation failed");
		return 0;
		}
		else{
		if(fscanf(tp,"%d %s %s %s %d %d %d",&newnode->trainnumber,
					newnode->trainname,
					newnode->source,
					newnode->destination,
					&newnode->totalseats,
					&newnode->waiting_list,
					&newnode->current_booking_seat_no)!=7)
			{
				free(newnode);
				break;
			}
		        newnode->next=NULL;
		}

		if(head==NULL)
		{
			head=newnode;
		}
		else{
		temp=head;
		while(temp->next!=NULL)
		{
			temp=temp->next;
		}

		temp->next=newnode;
		}
	}
	temp=head;
	while(temp!=NULL)
	{
		if(temp->trainnumber==trainnum)
		{
			temp->current_booking_seat_no=currseatnum;
			break;
		}
		temp=temp->next;



	}
	fclose(tp);

	FILE *pp=NULL;
	pp=fopen("traininfo.txt","w");

	temp=head;
	while(temp!=NULL)
	{
		fprintf(pp,"%d %s %s %s %d %d %d\n",temp->trainnumber,
					temp->trainname,
					temp->source,
					temp->destination,
					temp->totalseats,
					temp->waiting_list,
					temp->current_booking_seat_no);
		temp=temp->next;
	}


	fclose(pp);
	temp=head;
	while(temp!=NULL)
	{
		struct train *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;

	
	}
	else
	{
		int booked;
		if((booked=check_canceled(seat,trainnum,date))==0)
		{
			printf("booking successful\n");
			return 1;
		}
		else if(booked<seat)
		{
			printf("%d seats successfully booked\n",seat-booked);
			return 1;
		}
		else if(booked==seat)
		{
		printf("no seats available\n");
		return 0;
		}
	}
	
	return 1;



}
			

int searchtrain(int trainnum)
{
	struct train *head=NULL,*newnode=NULL,*temp=NULL;
	FILE *fp=NULL;
	fp=fopen("traininfo.txt","r");
	if(fp==NULL)
	{
		printf("file not found");
		return 0;
	}

	while(1)
	{
		newnode=calloc(1,sizeof(struct train));
		if(newnode==NULL)
		{
		printf("memory allocation failed");
		return 0;
		}
		else{
		if(fscanf(fp,"%d %s %s %s %d %d %d",&newnode->trainnumber,
					newnode->trainname,
					newnode->source,
					newnode->destination,
					&newnode->totalseats,
					&newnode->waiting_list,
					&newnode->current_booking_seat_no)!=7)
			{
				free(newnode);
				break;
			}
		        newnode->next=NULL;
		}

		if(head==NULL)
		{
			head=newnode;
		}
		else{
		temp=head;
		while(temp->next!=NULL)
		{
			temp=temp->next;
		}

		temp->next=newnode;
		}
	}
	fclose(fp);

	temp=head;
	while(temp!=NULL)
	{
		if(temp->trainnumber==trainnum)
		{
		currseatnum=temp->current_booking_seat_no;
		printf("train name: %s\n",temp->trainname);
		printf("source : %s\n",temp->source);
		printf("destination: %s\n",temp->destination);
		printf("number of seats: %d\n",temp->totalseats);
		total_seats=temp->totalseats;
		free(head);
		return 1;
		}
		temp=temp->next;
	}
	printf("train not found\n");
	temp=head;
	while(temp!=NULL)
	{
		struct train *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;

	return 0;
}




int displaytrains()
{
	struct train *head=NULL,*newnode=NULL,*temp=NULL;
	FILE *fp=NULL;
	fp=fopen("traininfo.txt","r");
	if(fp==NULL)
	{
		printf("file not found");
		return 0;
	}

	while(1)
	{
		newnode=calloc(1,sizeof(struct train));
		if(newnode==NULL)
		{
			printf("memory allocation failed\n");
			return 0;
		}
		else
		{
			if(fscanf(fp,"%d %s %s %s %d %d %d",&newnode->trainnumber,
					newnode->trainname,
					newnode->source,
					newnode->destination,
					&newnode->totalseats,
					&newnode->waiting_list,
					&newnode->current_booking_seat_no)!=7)
			{
				free(newnode);
				break;
			}
			newnode->next=NULL;
		}

		if(head==NULL)
		{
			head=newnode;
		}
		else
		{
			temp=head;

			while(temp->next!=NULL)
			{
				temp=temp->next;
			}

			temp->next=newnode;
		}
	}

	fclose(fp);

	temp=head;

	while(temp!=NULL)
	{
		printf("train number: %d\n",temp->trainnumber);
		printf("train name: %s\n",temp->trainname);
		printf("source : %s\n",temp->source);
		printf("destination: %s\n",temp->destination);
		printf("number of seats: %d\n",temp->totalseats);

		temp=temp->next;
	}
	temp=head;
	while(temp!=NULL)
	{
		struct train *next=temp->next;
		free(temp);
		temp=next;
	}
	head=NULL;

	return 1;
}








int searchuser(char *user,char *pass)
{
	struct user d;
	FILE *fp=NULL;
	fp=fopen("data.txt","r");

	while(fscanf(fp,"%s %s",d.nameenterd,d.passenterd)==2)
	{
		if(strcmp(d.nameenterd,user)==0)
		{
			if(strcmp(d.passenterd,pass)==0)
			{
				fclose(fp);
				return 1;
			}
		}
	}
	printf("incorrect username or password\n");
	return 0;
}
			

int validate(char *pass)
{
	char *ptr=pass;
	int upper=0,lower=0,num=0,special=0;
	while(*ptr)
	{
		if(isupper(*ptr))
			upper=1;
		else if(islower(*ptr))
			lower=1;
		else if(isdigit(*ptr))
			num=1;
		else
			special=1;
		ptr++;
	}
	if(((strlen(pass))>8) && upper && lower && num && special)
	{
		return 1;
	}
	return 0;
}

int checkuser(char *ptr)
{
	struct user d;
	FILE *fp=NULL;
	fp=fopen("data.txt","r+");
	if(fp==NULL)
	{
		printf("file not found");
		return 0;
	}

	while(fscanf(fp,"%s %s",d.nameenterd,d.passenterd)==2)
	{
		if(strcmp(d.nameenterd,ptr)==0)
		{
			printf("username already in use\n");
			fclose(fp);
			return 0;
		}
	}
	fclose(fp);
	return 1;
}

int checkin(char *user,char *pass)
{
	struct user u;
	FILE *fp=NULL;
	fp=fopen("data.txt","a");
	if(fp==NULL)
	{
		printf("file not found");
		return 0;
	}
	strcpy(u.nameenterd,user);
	strcpy(u.passenterd,pass);


	fprintf(fp,"%s %s\n",u.nameenterd,u.passenterd);
	printf("successfully registered\n");

	fclose(fp);
	return 1;
}
