#include <stdio.h>
#include <string.h>

struct hotel{
	char name[50];
	int age;
	int days_of_stay;
	float total_bill;
	int room;
};

void add_booking(int *ptr);
void view_booking();
void search_booking();
void modify_booking(int *ptr);
void delete_booking(int *ptr);
void checkout_and_billing(int *ptr);

int main()
{
	struct hotel R;
	int choice, choose, x=1;
	int rooms[50]={0};                 // 0 = room is available,   1 = room is occupied.
	int *ptr = rooms;                 // The total number of rooms in the hotel is 50, hence 50 bookings can be made.
	FILE *fp = fopen("Hotel.txt", "r");
	if(fp != NULL)
	{
		while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", R.name, &R.age, &R.days_of_stay, &R.total_bill, &R.room) != EOF)
		{
			if(R.room >= 1 && R.room <= 50)
			{
				ptr[R.room - 1] = 1;
			}
		}
		fclose(fp);
	}
	while(x != 0)
	{
		printf("\n=====Welcome to ARF Grand Hotel=====\n\n");
		printf("We are glad to have you with us and hope your stay feels comfortable from the moment you arrive. Our rooms are priced at 10,000 per night.Enjoy your time here.\n");
		printf("1. Add booking.\n");
		printf("2. View booking.\n");
		printf("3. Search booking.\n");
		printf("4. Modify booking.\n");
		printf("5. Delete booking.\n");
		printf("6. Check-out and billing.\n\n");
		printf("Please select any of the option above...\n");
		scanf("%d", &choice);
		
		switch(choice)
		{
			case 1:
				add_booking(rooms);
				printf("Do you want to go back to the menu or exit?\n1. menu\t2. exit\n");
				scanf("%d", &choose);
				switch(choose)
				{
					case 1:
						break;
					case 2:
						printf("Thank You for visiting! Hope to see you again :)\n");
						x = 0;
				}
				break;
			case 2:
				view_booking();
				printf("Do you want to go back to the menu or exit?\n1. menu\t2. exit\n");
				scanf("%d", &choose);
				switch(choose)
				{
					case 1:
						break;
					case 2:
						printf("Thank You for visiting! Hope to see you again :)\n");
						x = 0;
				}
				break;
			case 3:
				search_booking();
				printf("Do you want to go back to the menu or exit?\n1. menu\t2. exit\n");
				scanf("%d", &choose);
				switch(choose)
				{
					case 1:
						break;
					case 2:
						printf("Thank You for visiting! Hope to see you again :)\n");
						x = 0;
				}
				break;
			case 4:
				modify_booking(rooms);
				printf("Do you want to go back to the menu or exit?\n1. menu\t2. exit\n");
				scanf("%d", &choose);
				switch(choose)
				{
					case 1:
						break;
					case 2:
						printf("Thank You for visiting! Hope to see you again :)\n");
						x = 0;
				}
				break;
			case 5:
				delete_booking(rooms);
				printf("Do you want to go back to the menu or exit?\n1. menu\t2. exit\n");
				scanf("%d", &choose);
				switch(choose)
				{
					case 1:
						break;
					case 2:
						printf("Thank You for visiting! Hope to see you again :)\n");
						x = 0;
				}
				break;
			case 6:
				checkout_and_billing(rooms);
				printf("Thank You for visiting! Hope to see you again :)\n");
				x = 0;
		}
	}
}

void add_booking(int *ptr)
{
	struct hotel a;
	int i, chosen_room=0;
	FILE *fp = fopen("Hotel.txt", "a");
	if(fp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	printf("Enter your name: ");
	scanf(" %[^\n]", a.name);
	printf("Enter your age: ");
	scanf("%d", &a.age);
	if(a.age < 18)
	{
		printf("Sorry! Your are not eligible to make a booking because you are underage\n");
		fclose(fp);
		return;
	}
	printf("Enter the number of nights you wish to stay: ");
	scanf("%d", &a.days_of_stay);
	a.total_bill = a.days_of_stay * 10000;
	printf("Total Rooms: 50\nAvailable Rooms:\n");
	for(i=0; i<50; i++)
	{
		if(ptr[i] == 0)
		{
			printf("|%d| ", i+1);
		}
	}
	printf("\nEnter the room number you wish to book between 1 to 50: ");
	scanf("%d", &chosen_room);
	if(chosen_room >50 || chosen_room < 1)
	{
		printf("Invalid room number! Choose between 1 to 50.\n");
		fclose(fp);
		return;
	}
	else if(ptr[chosen_room - 1] == 1)
	{
		printf("Sorry! Room no. %d is occupied\n", chosen_room);
	}
	else if(ptr[chosen_room - 1] == 0)
	{
		a.room = chosen_room;
		ptr[chosen_room - 1] = 1;
		printf("Room no. %d booked succesfully!\n", a.room);
		fprintf(fp, "%s|%d|%d|%f|%d\n", a.name, a.age, a.days_of_stay, a.total_bill, a.room);
	}
	fclose(fp);
}

void view_booking()
{
	struct hotel b;
	FILE *fp = fopen("Hotel.txt", "r");
	if(fp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", b.name, &b.age, &b.days_of_stay, &b.total_bill, &b.room) != EOF)
	{
		printf("Name: %s\nAge: %d\nRoom No. %d\nFor Nights: %d\nTotal Bill: %.2f\n\n", b.name, b.age, b.room, b.days_of_stay, b.total_bill);
	}
	fclose(fp);
}

void search_booking()
{
	struct hotel c;
	char search_name[50]={'\0'};
	int found=0;
	FILE *fp = fopen("Hotel.txt", "r");
	if(fp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	printf("Enter your name: ");
	scanf(" %[^\n]", search_name);
	while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", c.name, &c.age, &c.days_of_stay, &c.total_bill, &c.room) != EOF)
	{
		if(strcmp(c.name, search_name) == 0)
		{
			found = 1;
			printf("Name: %s\nAge: %d\nRoom No. %d\nFor Nights: %d\nTotal Bill: %.2f\n\n", c.name, c.age, c.room, c.days_of_stay, c.total_bill);
		}
	}
	if(found == 0)
	{
		printf("No Booking details were found.\n");
	}
	fclose(fp);
}

void modify_booking(int *ptr)
{
	struct hotel d;
	char search_name[50]={'\0'};
	int i, chosen_room=0, found=0;
	int modify_age=0, modify_days_of_stay=0;
	FILE *fp = fopen("Hotel.txt", "r");
	FILE *temp = fopen("updatedfile.txt", "w");
	if(fp == NULL || temp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	printf("Enter your name: ");
	scanf(" %[^\n]", search_name);
	while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", d.name, &d.age, &d.days_of_stay, &d.total_bill, &d.room) != EOF)
	{
		if(strcmp(d.name, search_name) == 0)
		{
			found = 1;
			printf("Enter your age: ");
			scanf("%d", &modify_age);
			if(modify_age < 18)
			{
				printf("Sorry! Your are not eligible to make a booking because you are underage\n");
				fclose(fp);
				fclose(temp);
				return;
			}
			d.age = modify_age;
			printf("Enter the number of nights you wish to stay: ");
			scanf("%d", &modify_days_of_stay);
			d.days_of_stay = modify_days_of_stay;
			d.total_bill = d.days_of_stay * 10000;
			printf("Total Rooms: 50\nAvailable Rooms:\n");
			for(i=0; i<50; i++)
			{
				if(ptr[i] == 0)
				{
					printf("|%d| ", i+1);
				}
			}
			printf("\nEnter the room number you wish to book between 1 to 50: ");
			scanf("%d", &chosen_room);
			if(chosen_room >50 || chosen_room < 1)
			{
				printf("Invalid room number! Choose between 1 to 50.\n");
				fclose(fp);
				return;
			}
			else if(ptr[chosen_room - 1] == 1)
			{
				printf("Sorry! Room no. %d is occupied\n", chosen_room);
			}
			else if(ptr[chosen_room - 1] == 0)
			{
				ptr[d.room - 1] = 0;
				d.room = chosen_room;
				ptr[chosen_room - 1] = 1;
				printf("Room no. %d booked succesfully!\n", d.room);
			}
		}
		fprintf(temp, "%s|%d|%d|%f|%d\n", d.name, d.age, d.days_of_stay, d.total_bill, d.room);
	}
	if(found == 0)
	{
		printf("No Booking details were found.\n");
	}
	fclose(fp);
	fclose(temp);
	remove("Hotel.txt");
	rename("updatedfile.txt", "Hotel.txt");
}

void delete_booking(int *ptr)
{
	struct hotel e;
	int found=0;
	char search_name[50]={'\0'};
	FILE *fp = fopen("Hotel.txt", "r");
	FILE *temp = fopen("updatedfile.txt", "w");
	if(fp == NULL || temp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	printf("Enter your name: ");
	scanf(" %[^\n]", search_name);
	while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", e.name, &e.age, &e.days_of_stay, &e.total_bill, &e.room) != EOF)
	{
		if(strcmp(e.name, search_name) == 0)
		{
			found = 1;
			ptr[e.room - 1] = 0;
		}
		else
		{
			fprintf(temp, "%s|%d|%d|%f|%d\n", e.name, e.age, e.days_of_stay, e.total_bill, e.room);
		}
	}
	if(found == 1)
	{
		printf("Booking details deleted successfully.\n");
	}
	else
	{
		printf("No Booking details were found.\n");
	}
	fclose(fp);
	fclose(temp);
	remove("Hotel.txt");
	rename("updatedfile.txt", "Hotel.txt");
}

void checkout_and_billing(int *ptr)
{
	struct hotel f;
	char search_name[50]={'\0'};
	int found=0;
	FILE *fp = fopen("Hotel.txt", "r");
	if(fp == NULL)
	{
		printf("Error in opening file!");
		return;
	}
	printf("Enter your name: ");
	scanf(" %[^\n]", search_name);
	while(fscanf(fp, " %49[^|]|%d|%d|%f|%d\n", f.name, &f.age, &f.days_of_stay, &f.total_bill, &f.room) != EOF)
	{
		if(strcmp(f.name, search_name) == 0)
		{
			found = 1;
			printf("Check-out done successfully! Your Total Bill is: %.2f\n", f.total_bill);
			ptr[f.room - 1] = 0;
		}
	}
	if(found == 0)
	{
		printf("No Booking details were found.\n");
	}
	fclose(fp);
}