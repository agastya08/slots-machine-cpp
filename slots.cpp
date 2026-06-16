#include <iostream>
#include <ctime>
#include <windows.h>
#include <limits>

int roll(int bet, int &balance){
	const std::string symbols[] = {u8"🍎", u8"🍌", u8"🍊", u8"🍕", u8"🍔", u8"🥭"};
	int slot1 = rand()%6;
	int slot2 = rand()%6;
	int slot3 = rand()%6;

	if(bet <= 0){
		std::cout << "Invalid Bet!\n";
		return 1;
	}
	
	if(bet <= balance){
		balance -= bet;
		std::cout << symbols[slot1] << "|" << symbols[slot2] << "|" << symbols[slot3] << "\n";

		if(slot1 != slot2 && slot2 != slot3 && slot1 != slot3){
			std::cout << "YOU LOST!\n";
			std::cout << "You balance is now $" << balance << "\n";
		}

		else if(slot1 == slot2 && slot2 == slot3){
			std::cout << "JACKPOT!\n";
			std::cout << "YOU WIN $" << bet*2 << "\n";
			balance += bet*3;
			std::cout << "Your balance is now $" << balance << "\n";
		}

		else{
			std::cout << "You win $" << bet/2 << "\n";
			balance += (bet + bet/2);
			std::cout << "Your balance is now $" << balance << "\n";
		}

	}
	else{
		std::cout << "You cannot bet more than your balance!\n";
	}
	return 0;
}

void deposit(int amount, int &balance){
	if(amount > 0){
		balance += amount;
		std::cout << "Deposited $" << amount << ". Your balance is now $" << balance << "\n";
	}
	else{
		std::cout << "Invalid Amount!\n";
	}
	
}

void withdraw(int amount, int &balance){
	if(amount > 0){
		if(amount <= balance){
			balance -= amount;
			std::cout << "Withdrawn $" << amount << ". Your balance is now $" << balance << "\n";
		}
		else{
			std::cout << "You can not withdraw more than your balance!\n";
		}
	}
	else{
		std::cout << "Invalid Amount!\n";
	}
}

int main(){
	
	SetConsoleOutputCP(CP_UTF8);
	
	srand(time(0));
	
	std::string choice;
	int balance = 0;
	
	do{
		std::cout << "1. Roll\n";
		std::cout << "2. Deposit Money\n";
		std::cout << "3. Withdraw Money\n";
		std::cout << "4. Check Balance\n";
		std::cout << "5. Exit\n";
		std::getline(std::cin >> std::ws, choice);
		
		if(choice == "1"){
			if(balance == 0){
				std::cout << "You dont have money to bet!\n";
				continue;
			}
			int bet;
			std::cout << "Enter amount to bet: ";
			if(!(std::cin >> bet)){
				std::cout << "Invalid Bet!\n";
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}
			else{
				roll(bet, balance);
			}
		}
		else if(choice == "2"){
			int amount;
			std::cout << "Enter amount to deposit: ";
			if(!(std::cin >> amount)){
				std::cout << "Invalid Amount!\n";
				std::cin.clear();
        		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				continue;
			}
			else{
				deposit(amount, balance);
			}
			
		}
		else if(choice == "3"){
			int amount;
			std::cout << "Enter amount to withdraw: ";
			if(!(std::cin >> amount)){
				std::cout << "Invalid Amount!\n";
				std::cin.clear();
        		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				continue;
			}
			else{
				withdraw(amount, balance);
			}
		}
		else if(choice == "4"){
			std::cout << "Your balance is: $" << balance << "\n";
		}
		else if(choice == "5"){
			std::cout << "Thanks for playing!\n";
			break;
		}
		else{
			std::cout << "Invalid Choice!\n";
		}
		
	}while(choice != "5");
	
	return 0;
}