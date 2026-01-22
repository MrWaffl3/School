#include <iostream>
#include <conio.h>

using namespace std;

struct node
{
	int val;
	node* next;
};

node* create_linked_list() {
	return new node();
}

node* create_linked_list(int value) {
	return new node{ value, nullptr };
}

node* insertAtStart(int val, node* head)
{
	node* newnode = new node{ val, nullptr };
	newnode->next = head;
	return newnode;
}

node* deleteAtStart(node* head)
{	
	if (head == nullptr)
		return nullptr;

	node* curr = head;
	head = head->next;
	delete curr;
	return head;
}

node* deleteAtEnd(node* head)
{
	if (head == nullptr)
		return nullptr;

	if (head->next == nullptr) {
		delete head;
		return nullptr;
	}

	node* prev = head;
	node* curr = head->next;

	while (curr->next != nullptr)
	{
		prev = prev->next;
		curr = curr->next;
	}

	prev->next = nullptr;
	delete curr;
	return head;
}

node* deleteAtPos(node* head, int pos)
{
	if (head == nullptr)
		return nullptr;

	if (head->next == nullptr) {
		delete head;
		return nullptr;
	}
	
	node* current = head->next;
	node* prev = head;

	while (current->next != nullptr && pos > 0)
	{
		prev = prev->next;
		current = current->next;
		pos--;
	}

	if (pos > 0)
	{
		prev->next = nullptr;
		delete current;
		return head;
	}

	prev->next = current->next;
	delete current;

	return head;
}

node* insertAtEnd(int val, node* head) 
{
	node* newnode = new node{ val, nullptr };
	if (head == nullptr) {
		return newnode;
	}

	node* current = head;

	while (current->next != nullptr) {
		current = current->next;
	}

	current->next = newnode;
	return head;
}

node* insertAtPos(int val, node* head, int pos)
{
	node* current = head;

	while (current->next != nullptr && pos > 0)
	{
		current = current->next;
		pos--;
	}

	if (pos > 0)
	{
		node* newnode = new node{ val, nullptr };
		current->next = newnode;

		return head;
	}
	
	node* newnode = new node{ val, nullptr };

	node* after = current->next;
	current->next = newnode;
	newnode->next = after;

	return head;
}

node* addSecond(node* head1, node* head2)
{
	if (head1 == nullptr)
		return head2;

	node* curr = head1;
	while (curr->next != nullptr) {
		curr = curr->next;
	}

	curr->next = head2;

	return head1;
}

void traverseList(node* head) {
	if (head == nullptr)
		cout << "lista jest pusta" << endl;

	node* current = head;
	while (current != nullptr) {
		cout << current->val << endl;
		current = current->next;
	}
}

int countList(node* head)
{
	if (head == nullptr)
		return 0;

	node* current = head;
	int index = 0;

	while (current->next != nullptr)
	{
		current = current->next;
		index++;
	}
	index++;

	return index;
}

bool isLooped(node* head) 
{
	node* prev = head;
	node* curr = head->next;

	while (curr->next != nullptr)
	{
		prev = prev->next;

		curr = curr->next;
		curr = curr->next;

		if (curr == prev)
			return true;
	}

	return false;
}

int main()
{
	node* head = create_linked_list(0);
	node* head2 = create_linked_list(99);
	node* head3 = create_linked_list(1);

	head = insertAtStart(4, head);
	head = insertAtStart(3, head);
	head = insertAtStart(2, head);
	head = insertAtStart(1, head);

	head2 = insertAtEnd(99, head2);
	head2 = insertAtEnd(99, head2);
	head2 = insertAtEnd(99, head2);
	head2 = insertAtEnd(99, head2);

	while (true) 
	{
		//system("CLS");

		cout << "|=================================================|" << endl;
		cout << "|                      CONSOLE                    |" << endl;
		cout << "|=================================================|" << endl;
		cout << "| 1. Dodaj na sam start                           |" << endl;
		cout << "| 2. Dodaj na sam koniec                          |" << endl;
		cout << "| 3. Dodaj po srodku                              |" << endl;
		cout << "| 4. Usun pierwsza                                |" << endl;
		cout << "| 5. Usun ostatnia                                |" << endl;
		cout << "| 6. Usun po srodku                               |" << endl;
		cout << "| 7. Dlugosc listy                                |" << endl;
		cout << "| 8. Polacz dwie listy                            |" << endl;
		cout << "|                                                 |" << endl;
		cout << "| 99. Generuj liste                               |" << endl;
		cout << "|=================================================|" << endl;
		cout << "| Wybierz opcje: ";
		
		int odp;
		cin >> odp;
		switch (odp)
		{
		case 1:
			cout << endl << "Podaj wartosc node'a: ";
			int value;
			cin >> value;
			head = insertAtStart(value, head);
			cout << endl << endl << endl;
			break;

		case 2:
			cout << endl << "Podaj wartosc node'a: ";
			int value3;
			cin >> value3;
			head = insertAtEnd(value3, head);
			cout << endl << endl << endl;
			break;

		case 3:
			cout << endl << "Podaj wartosc node'a: ";
			int value1;
			cin >> value1;
			cout << endl << "Podaj pozycje node'a: ";
			int value2;
			cin >> value2;
			head = insertAtPos(value1, head, value2);
			cout << endl << endl << endl;
			break;

		case 4:
			head = deleteAtStart(head);
			cout << endl << "Usunieto pierwszego node'a";
			cout << endl << endl << endl;
			break;

		case 5:
			head = deleteAtEnd(head);
			cout << endl << "Usunieto ostatniego node'a";
			cout << endl << endl << endl;
			break;

		case 6:
			cout << endl << "Podaj pozycje node'a: ";
			int value999;
			cin >> value999;

			head = deleteAtPos(head, value999);

			cout << endl << "Usunieto node'a na pos: " << value999;
			cout << endl << endl << endl;
			break;

		case 7:
			cout << endl << endl;
			cout << "Dlugosc listy to " << countList(head);
			cout << endl << endl;
			break;

		case 8:
			head = addSecond(head, head2);
			cout << endl << "Polaczono dwie listy";
			break;

		case 99:
			cout << endl << endl;
			traverseList(head);
			break;

		default:
			return 0;
			break;
		}
		_getch();
	}
}