struct host
{
	char username[20];
	char password[20];
	struct host *next;
};


struct passenger
{
	int trainnumber;
	char date[30];
	int seatnum;
	char passengername[30];
	int age;
	char gender[10];
	struct passenger *next;
};	


struct train
{
	int trainnumber;
	char trainname[30];
	char source[30];
	char destination[30];
	int totalseats;
	int waiting_list;
	int current_booking_seat_no;
	struct train *next;
};

struct user
{
	char nameenterd[20];
	char passenterd[20];
};

int addtrain();

int hostlog();

int validdate(char *);

int searchbooking(int,char *,short int);

int searchremovepassenger(int,char *,int);

int passengerpack(int,int,char *);

int displaytrains();

int searchtrain(int);

int searchuser(char *,char *);

int validate(char *);

int checkin(char *,char *);

int checkuser(char *);

