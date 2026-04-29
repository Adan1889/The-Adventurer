/*
	Name: The Adventurer
*/

#include<iostream>
#include<vector>
#include<cstdlib>
#include<ctime>
#include<conio.h>
#include<Windows.h>
#include<sstream>
#include<string>

using namespace std;

void Text_Color(int, int);
int InputCheck_INT(string);

//Establece la posicion de cualquier entidad.
class Position
{
	//Coordenadas.
	public : int x = 0, y = 0;

	//Establece la posicion utilizando INT.
	public : void Set(int SetX, int SetY)
	{
		x = SetX;
		y = SetY;
	}

	//Establece la posicion utilizando otra posicion.
	public : void Set(Position NewPosition)
	{
		x = NewPosition.x;
		y = NewPosition.y;
	}

	//Establece la posicion X.
	public : void SetX(int X)
	{
		x = X;
	}

	//Establece la posicion Y.
	public : void SetY(int Y)
	{
		y = Y;
	}

	//Indica si la posicion equivale a otra posicion.
	public : bool isEqual(Position Pos)
	{
		if (Pos.x == x && Pos.y == y)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	//Indica si la posicion equivale a otra posicion, utilizando INT.
	bool isEqual(int GetX, int GetY)
	{
		if (GetX == x && GetY == y)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
};

//Jugador principal.
class Player
{
	public : Position position;

	//Se utiliza para guardar los objetos.
	public : vector<string> Inventory;

	//Caracteristicas del jugador:
	public : char Body = 'P';
	public : int BodyColor = 10;
	public : int ShadowColor = 0;

	//Maneja las entradas del jugador:
	public : char Input = ' ';
	public : char LastInput = ' ';

	//Permite que el jugador se mueva o indique si esta vivo.
	public : bool CanMove = true;

	//Maneja el movimiento del jugador.
	public : void Movement()
	{
		//Verifica si el jugador se puede mover y presiono el teclado.
		if (_kbhit() && CanMove)
		{
			Input = _getch();

			//Se mueve a la direccion de la tecla (W,A,S,D).
			//Luego lo establece como ultima entrada.
			if (Input == 'W' || Input == 'w')
			{
				position.y++;
				LastInput = 'W';
			}
			else if (Input == 'A' || Input == 'a')
			{
				position.x--;
				LastInput = 'A';
			}
			else if (Input == 'S' || Input == 's')
			{
				position.y--;
				LastInput = 'S';
			}
			else if (Input == 'D' || Input == 'd')
			{
				position.x++;
				LastInput = 'D';
			}
		}
	}

	//Establece la ultima posicion del jugador.
	public : void SetToLastPosition()
	{
		CanMove = false;

		//Verifica si exite una ultima entrada.
		if (LastInput != ' ')
		{
			//Establece la posicion opuesta a la entrada.
			switch (LastInput)
			{
			case 'S':
				position.y++;
				break;
			case 'D':
				position.x--;
				break;
			case 'W':
				position.y--;
				break;
			case 'A':
				position.x++;
				break;
			
			}
			LastInput = ' ';
		}
		CanMove = true;
	}

	//Anade el objeto establecido.
	public : void AddItem(string item)
	{
		Inventory.push_back(item);
	}

	//Remueve el objeto establecido.
	public : void RemoveItem(string item)
	{
		for (int i = 0; i < Inventory.size(); i++)
		{
			if (Inventory[i] == item)
			{
				Inventory.erase(Inventory.begin() + i);
				break;
			}
		}
	}

	//Verifica si el objeto establecido existe.
	public : bool GetItem(string item)
	{
		bool Found = false;
		for (int i = 0; i < Inventory.size(); i++)
		{
			if (Inventory[i] == item)
			{
				Found = true;
				break;
			}
			else
			{
				Found = false;
			}
		}
		return Found;
	}
	
	//Muestra todo los elementos del inventario.
	public : void InventoryShow()
	{
		cout << "\nInventory: ";
		for (int i = 0; i < Inventory.size(); i++)
		{
			cout << Inventory[i] << ", ";
		}
		cout << endl;
	}

	//Muestra el simbolo con temporales colores establecidos.
	public : void Show(int SetBodyColor, int SetShadowColor)
	{
		Text_Color(SetBodyColor, SetShadowColor);
		cout << Body;
		Text_Color(7, 0);
	}

	//Muestra el simbolo con los colores predeterminados.
	public : void Show()
	{
		Text_Color(BodyColor, ShadowColor);
		cout << Body;
		Text_Color(7, 0);
	}
}Player;

//Personajes o objetos interactivos.
class Npc
{
	public : Position position;

	//Se utiliza para guardar todos los NPC.
	vector<Npc> Group;

	//Caracteristicas de la entidad:
	char Body = '?';
	int BodyColor = 7;
	int ShadowColor = 0;

	//Indica si ya se interactuo.
	bool Interacted = false;

	//Indica el numero de la oracion.
	int DialogLine = 0;

	//Nombre y dialogo
	string Name = "[Bob]";
	vector<string> Dialog = { "Hello!", "GoodBye!" };

	//Muestra el dialogo y detiene el movimiento del jugador.
	void Talk()
	{
		Player.CanMove = false;
		Interacted = true;

		for (int i = 0; i < Dialog.size(); i++)
		{
			//Muestra los detalles y el dialogo.
			system("cls");
			cout << "\n" << Name << endl;
			cout << "---------------------------------------" << endl;
			Text_Color(8, 0);
			cout << "\n  " << Dialog[DialogLine] << "\n\n";
			Text_Color(7, 0);
			cout << "---------------------------------------\n" << endl;

			//Muestra las opciones.
			if (DialogLine < (Dialog.size() - 1))
			{
				cout << "  1) Next" << endl;

				if (InputCheck_INT("\nChoose: ") == 1)
				{
					DialogLine++;
				}
				else
				{
					i--;
				}
			}
			else
			{
				cout << "  1) Leave" << endl;

				if (InputCheck_INT("\nChoose: ") == 1)
				{
					DialogLine = 0;
					Player.SetToLastPosition();
					Player.CanMove = true;
				}
				else
				{
					i--;
				}
			}
		}
	}

	//Crea una entidad con Nombre, Simbolo, Color del cuerpo, Color de sombra, y posicion.
	void Create(string NewName, char NewChar, int NewBodyColor, int NewShadowColor, int NewX, int NewY)
	{
		Npc NewNpc;
		NewNpc.Name = NewName;
		NewNpc.position.Set(NewX, NewY);
		NewNpc.Body = NewChar;
		NewNpc.BodyColor = NewBodyColor;
		NewNpc.ShadowColor = NewShadowColor;
		Group.push_back(NewNpc);
	}

	//Muestra y maneja todos los NPC creados y los muestra en sus posiciones.
	bool Update(Position FindPos)
	{
		bool Found = false;
		int Selected = 0;

		//Compara las posiciones de los NPC con la del mapa.
		for (int i = 0; i < Group.size(); i++)
		{
			if (Group[i].position.isEqual(FindPos))
			{
				Selected = i;
				Found = true;
				break;
			}
			else if (i >= Group.size())
			{
				Found = false;
			}
		}

		//Verifica si el jugador esta el la misma posicion del NPC, para comenzar dialogo.
		if (Player.position.isEqual(Group[Selected].position))
		{
			Group[Selected].Talk();
		}

		//Si encontro a un equivalente, muestra el personaje en su posicion.
		if (Found)
		{
			Text_Color(Group[Selected].BodyColor, Group[Selected].ShadowColor);
			cout << Group[Selected].Body;
			Text_Color(7, 0);
		}
		return Found;
	}

	//Devuelve cierto si alguno del grupo de npcs fue interactuado.
	bool AnyInteracted()
	{
		bool Found = false;
		for (int i = 0; i < Group.size(); i++)
		{
			if (Group[i].Interacted)
			{
				Found = true;
				break;
			}
		}
		return Found;
	}

	void IndicatorShow()
	{
		for (int i = 0; i < Group.size(); i++)
		{
			if (Group[i].Body != ' ' && Group[i].BodyColor != Group[i].ShadowColor)
			{
				Text_Color(Group[i].BodyColor, Group[i].ShadowColor);
				cout << Group[i].Body;
				Text_Color(7, 0);
				cout << " = " << Group[i].Name << ", ";
			}
		}
	}
};

//Barreras o coliciones.
class Collider
{
	public : Position position;

	//Se utiliza para guardar todos las barreras.
	vector<Collider> Group;

	//Caracteristicas de la barrera:
	char Body = '#';
	int BodyColor = 7;
	int ShadowColor = 0;

	//Crea una sola barrera con: Color de Simbolo, Color de sombra, Simbolo y posicion.
	void Create(int SetBodyColor, int SetShadowColor, char SetBody, int SetX, int SetY)
	{
		Collider NewCollider;
		NewCollider.Body = SetBody;
		NewCollider.BodyColor = SetBodyColor;
		NewCollider.ShadowColor = SetShadowColor;
		NewCollider.position.Set(SetX, SetY);
		Group.push_back(NewCollider);
	}

	//Crea un cuadrado de barrera con: Color de Simbolo, Color de sombra, Simbolo, Punto inicial y Punto final.
	void CreateBox(int SetBodyColor, int SetShadowColor, char SetBody, int SetStartX, int SetStartY, int SetEndX, int SetEndY)
	{
		Collider NewCollider;
		for (int y = SetStartY; y >= SetEndY; y--)
		{
			for (int x = SetStartX; x <= SetEndX; x++)
			{
				NewCollider.Body = SetBody;
				NewCollider.position.Set(x, y);
				NewCollider.BodyColor = SetBodyColor;
				NewCollider.ShadowColor = SetShadowColor;
				Group.push_back(NewCollider);
			}
		}
	}

	//Compara las posiciones de las coliciones con la del parametro.
	bool Update(Position FindPos)
	{
		bool Found = false;
		int Selected = 0;

		//Verifica la posicion de cada colicion, devuelve cierto si son iguales.
		for (int i = 0; i < Group.size(); i++)
		{
			//Compara las posiciones de las barreras con la del mapa.
			if (Group[i].position.isEqual(FindPos))
			{
				Selected = i;
				Found = true;
				break;
			}
		}

		//Verifica si el jugador esta en la misma posicion de las colliciones.
		for (int i = 0; i < Group.size(); i++)
		{
			//Si el jugador entra a la posicion del la barrera, establece la posicion anterior del jugador.
			if (Group[i].position.isEqual(Player.position))
			{
				Player.SetToLastPosition();
			}
		}

		//Muestra la barrera son sus simbolos y colores.
		if (Found)
		{
			Text_Color(Group[Selected].BodyColor, Group[Selected].ShadowColor);
			cout << Group[Selected].Body;
			Text_Color(7, 0);
		}
		return Found;
	}
};

//Area que se utiliza para pintar.
class Area
{
	public : Position position;

	//Se utiliza para guardar todos las areas.
	public : vector<Area> Group;

	//Caracteristicas del area:
	public : char Body = ' ';
	public : int BodyColor = 7;
	public : int ShadowColor = 0;

	//Crea una sola barrera con: Color de Simbolo, Color de sombra, Simbolo y posicion.
	public : void Create(int SetBodyColor, int SetShadowColor, char SetBody, int SetX, int SetY)
	{
		Area NewArea;
		NewArea.Body = SetBody;
		NewArea.position.Set(SetX, SetY);
		NewArea.BodyColor = SetBodyColor;
		NewArea.ShadowColor = SetShadowColor;
		Group.push_back(NewArea);
	}

	//Crea un cuadrado de areas con: Color de Simbolo, Color de sombra, Simbolo, Punto inicial y Punto final.
	public : void CreateBox(int SetBodyColor, int SetShadowColor, char SetBody, int SetStartX, int SetStartY, int SetEndX, int SetEndY)
	{
		Area NewArea;
		for (int y = SetStartY; y >= SetEndY; y--)
		{
			for (int x = SetStartX; x <= SetEndX; x++)
			{
				NewArea.Body = SetBody;
				NewArea.position.Set(x, y);
				NewArea.BodyColor = SetBodyColor;
				NewArea.ShadowColor = SetShadowColor;
				Group.push_back(NewArea);
			}
		}			
	}

	//Compara las posiciones de las coliciones con la del parametro.
	public : bool Update(Position FindPos)
	{
		bool Found = false;
		int Selected = 0;

		//Verifica la posicion de cada colicion, devuelve cierto si son iguales.
		for (int i = 0; i < Group.size(); i++)
		{
			//Verifica la posicion de cada area, devuelve cierto si son iguales.
			if (Group[i].position.isEqual(FindPos))
			{
				Selected = i;
				Found = true;
				break;
			}
		}

		//Muestra el area.
		if (Found)
		{
			//Indica si el jugador este en la misma posicion
			if (Group[Selected].position.isEqual(Player.position))
			{
				//Verifica si el la sombra es negra = 0, aplica un color brillante al jugador.
				if (Group[Selected].ShadowColor != 0)
				{
					Text_Color(0, Group[Selected].ShadowColor);
				}
				else
				{
					Text_Color(15, Group[Selected].ShadowColor);
				}
				cout << Player.Body;
				Text_Color(7, 0);
			}
			else
			{
				//Muestra el area y su caracteristicas.
				Text_Color(Group[Selected].BodyColor, Group[Selected].ShadowColor);
				cout << Group[Selected].Body;
				Text_Color(7, 0);
			}
		}
		return Found;
	}
};

//Mapa
class Map
{
	public : Position Map_Position;

	//Tamaño del mapa.
	public : const int SizeX = 41, SizeY = 16;

	//Nombre del mapa
	string Name = "Name Here";

	//Todas las coliciones.
	Collider Colliders;

	//Todas las areas.
	Area Areas;

	//Todos las entidades.
	Npc Npcs;
	Npc Traps;

	//Indica que se puede mostrar en la pantalla.
	bool ShowPlayerPosition = false;
	bool ShowMapSize = false;
	bool ShowName = true;
	bool ShowControls = true;
	bool ShowIndicator = true;

	string Message = "";

	//Muestra los elementos como: Npc, Coliciones
	void Display()
	{
		Player.Movement();
		cout << Name << "\n" << endl;

		//Imprime cada posicion, verifica si algunos aplica.
		for (int y = SizeY; y >= 0; y--)
		{
			for (int x = 0; x <= SizeX; x++)
			{
				Map_Position.Set(x, y);

				//Si el jugador esta en uno de los bordes, devuelvelo a su posicion anterior.
				if (Player.position.x <= 0 || Player.position.x >= SizeX)
				{
					Player.SetToLastPosition();
				}
				else if (Player.position.y <= 0 || Player.position.y >= SizeY)
				{
					Player.SetToLastPosition();
				}

				//Imprime la posicion de cada elemento, y aplica su comportamiento.
				if (y == 0 || y == SizeY)
				{
					//BORDE(Arriba y Abajo)
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7 | BACKGROUND_RED);
					cout << " ";
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
				}
				else if (x == 0 || x == SizeX)
				{
					//BORDE(Izquieda y Derecha)
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7 | BACKGROUND_RED);
					cout << " ";
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
				}
				else if (Npcs.Group.size() != 0 && Npcs.Update(Map_Position));//NPC
				else if (Traps.Group.size() != 0 && Traps.Update(Map_Position));//TRAMPAS
				else if (Colliders.Group.size() != 0 && Colliders.Update(Map_Position));//COLICIONES
				else if (Areas.Group.size() != 0 && Areas.Update(Map_Position));//AREAS
				else if (Player.position.isEqual(Map_Position))
				{
					//JUGADOR
					Player.Show();
				}
				else
				{
					//Ninguno aplica
					cout << " ";
				}
			}
			cout << endl;
		}

		//Instrucciones y indicadores
		if (ShowPlayerPosition)
		{
			cout << "\nPlayer ( X:" << Player.position.x << " , Y:" << Player.position.y << " )";
		}
		if (ShowMapSize)
		{
			cout << "\nMap ( X:" << SizeX << " , Y:" << SizeY << " )";
		}
		if (ShowControls)
		{
			cout << "\nControls: (W,A,S,D) to move your player.";
		}
		if (ShowIndicator)
		{
			cout << "\n\n";
			Npcs.IndicatorShow();
			cout << endl;
			Player.InventoryShow();
		}
		
		cout << Message << endl;

		Sleep(150);
		system("cls");
	}
};

Map Outside;
Map House;
Map Tunnel;

void Load_Outside()
{
	//Afuera
	Outside.Name = "Open Valley";

	Outside.Colliders.CreateBox(5, 5, ' ', 24, 7, 30, 7);//Casa Techo
	Outside.Colliders.CreateBox(5, 5, ' ', 25, 8, 29, 8);//Casa Techo
	Outside.Colliders.Create(5, 5, ' ', 27, 9);//Casa Techo
	Outside.Colliders.CreateBox(6, 6, ' ', 25, 6, 26, 5);//Casa
	Outside.Colliders.CreateBox(6, 6, ' ', 27, 7, 26, 5);//Casa
	Outside.Colliders.CreateBox(6, 6, ' ', 28, 6, 29, 5);//Casa
	Outside.Colliders.Create(6, 6, ' ', 27, 6);//Casa

	Outside.Colliders.CreateBox(4, 4, ' ', 19, 10, 21, 10);//Hojas
	Outside.Colliders.CreateBox(4, 4, ' ', 18, 9, 22, 8);//Hojas
	Outside.Colliders.Create(6, 6, ' ', 20, 7);//Tronco

	Outside.Colliders.CreateBox(8, 8, ' ', 24, 7, 30, 7);//Montana
	Outside.Colliders.CreateBox(8, 8, ' ', 16, 8, 40, 8);//Montana
	Outside.Colliders.CreateBox(8, 8, ' ', 10, 9, 40, 9);//Montana
	Outside.Colliders.CreateBox(8, 8, ' ', 3, 10, 40, 10);//Montana
	Outside.Areas.CreateBox(8, 8, ' ', 7, 11, 40, 11);//Montana
	Outside.Areas.CreateBox(8, 8, ' ', 11, 12, 40, 12);//Montana
	Outside.Areas.CreateBox(8, 8, ' ', 12, 13, 36, 13);//Montana
	Outside.Areas.CreateBox(8, 8, ' ', 14, 14, 33, 14);//Montana
	Outside.Areas.CreateBox(8, 8, ' ', 15, 15, 29, 15);//Montana
	Outside.Colliders.Create(8, 8, ' ', 35, 7);//Montana
	Outside.Colliders.Create(8, 8, ' ',37, 7);//Montana

	Outside.Areas.CreateBox(2, 2, ' ', 25, 4, 29, 2);//Sombra
	Outside.Areas.CreateBox(2, 2, ' ', 3, 9, 9, 9);//Sombra
	Outside.Areas.CreateBox(2, 2, ' ', 10, 8, 15, 8);//Sombra
	Outside.Areas.CreateBox(2, 2, ' ', 16, 7, 40, 7);//Sombra
	Outside.Areas.CreateBox(2, 2, ' ', 24, 6, 30, 6);//Sombra

	Outside.Colliders.CreateBox(2, 2, ' ', 1, 3, 3, 3);//Sombra
	Outside.Colliders.CreateBox(2, 2, ' ', 4, 2, 10, 2);//Sombra
	Outside.Colliders.CreateBox(2, 2, ' ', 11, 1, 17, 1);//Sombra

	Outside.Areas.CreateBox(6, 6, ' ', 1, 2, 10, 1);//Tierra

	Outside.Areas.CreateBox(15, 15, ' ', 1, 15, 4, 14);//Nube
	Outside.Areas.Create(15, 15, ' ', 5, 15);//Nube
	Outside.Areas.CreateBox(15, 15, ' ', 6, 13, 7, 13);//Nube
	Outside.Areas.CreateBox(15, 15, ' ', 9, 15, 11, 15);//Nube
	Outside.Areas.CreateBox(15, 15, ' ', 35, 15, 38, 15);//Nube

	Outside.Colliders.CreateBox(1, 1, ' ', 1, 11, 6, 10);//Mar
	Outside.Areas.CreateBox(11, 11, ' ', 1, 15, 40, 10);//Cielo
	Outside.Areas.CreateBox(10, 10, ' ', 1, 9, 40, 1);//Suelo

	Outside.Npcs.Create("Tree", 'T', 0, 6, 20, 6);
	Outside.Npcs.Group[0].Dialog = { "Just a tree.." };
	Outside.Npcs.Create("House Door", 'D', 15, 5, 27,5);
	Outside.Npcs.Group[1].Dialog = {"[Opening Door]", "[You enter the house]"};
	Outside.Npcs.Create("Cave Entrence", 'C', 15, 0, 36,7);
	Outside.Npcs.Group[2].Dialog = { "[Entering the Cave]", "[You open a Wooden Door]" };
}

void Load_House()
{
	//Casa
	House.Name = "Old Mans House";
	House.Colliders.CreateBox(11, 11, ' ', 16, 12, 17, 11);//Ventana
	House.Colliders.CreateBox(11, 11, ' ', 24, 12, 25, 11);//Ventana
	House.Colliders.CreateBox(7, 7, ' ', 19, 11, 22, 11);//Encima de horno
	House.Colliders.CreateBox(0, 0, ' ', 20, 9, 21, 9);//Entrada de horno
	House.Colliders.CreateBox(8, 8, ' ', 19, 12, 22, 9);//Horno

	House.Colliders.CreateBox(15, 15, ' ', 25, 9, 26, 9);//Almohada
	House.Colliders.CreateBox(4, 4, ' ', 25, 8, 26, 7);//Cover de cama

	House.Areas.CreateBox(5, 5, ' ', 17, 7, 23, 6);//Carpet

	House.Colliders.CreateBox(14, 14, ' ', 15, 12, 26, 10);//Pared
	House.Areas.CreateBox(6, 6, ' ', 15, 12, 26, 4);//Suelo

	//Bordes
	House.Colliders.CreateBox(4, 4, ' ', 15, 10, 26, 10);
	House.Colliders.CreateBox(0, 0, ' ', 14, 4, 27, 4);
	House.Colliders.CreateBox(0, 0, ' ', 14, 10, 14, 4);
	House.Colliders.CreateBox(0, 0, ' ', 27, 10, 27, 4);

	House.Npcs.Create("Door", 'D', 15,5,21,5);
	House.Npcs.Group[0].Dialog = { "[Opening Door]","[You leave the house]" };
	House.Npcs.Create("Old Man", 'O', 0, 6, 23, 8);
	House.Npcs.Group[1].Dialog = { "Oh, hello!","I need your help...", "I need you to cut some wood.", "So I can use it in the furnace...", "I'll give an Axe to work on..", "Oh, and thanks :)"};
}

void Load_Tunnel()
{
	//Tunel Inicial
	Tunnel.Name = "Abandoned Tunnel";
	Tunnel.Colliders.CreateBox(6, 6, ' ', 13, 11, 13, 8);//Columna
	Tunnel.Colliders.CreateBox(6, 6, ' ', 23, 11, 23, 8);//Columna
	Tunnel.Colliders.CreateBox(0, 0, ' ', 15, 6, 17, 5);//Hoyo
	Tunnel.Colliders.CreateBox(0, 0, ' ', 22, 8, 22, 7);//Hoyo
	Tunnel.Colliders.CreateBox(0, 0, ' ', 15, 11, 19, 11);//Hoyo en la pared
	Tunnel.Colliders.CreateBox(0, 0, ' ', 16, 10, 17, 10);//Hoyo en la pared
	Tunnel.Colliders.CreateBox(7, 7, ' ', 10, 11, 26, 9);//Pared
	Tunnel.Areas.CreateBox(8, 8, ' ', 10, 11, 26, 5);//Suelo

	//Bordes
	Tunnel.Colliders.CreateBox(0, 0, ' ', 9, 9, 9, 5);
	Tunnel.Colliders.CreateBox(0, 0, ' ', 9, 4, 27, 4);
	Tunnel.Colliders.CreateBox(0, 0, ' ', 27, 9, 27, 5);

	Tunnel.Npcs.Create("Entrance Door", 'D', 0, 6, 10, 7);//0
	Tunnel.Npcs.Group[0].Dialog = { "[Opening Door]", "[You leave the tunnel]" };
	Tunnel.Npcs.Create("Wood Debris", 'W', 0, 6, 22, 5);//3
	Tunnel.Npcs.Group[1].Dialog = { "[Debris block your path]", "These wooden debris blocks your path;\n you need a way through to get past!" };
	Tunnel.Npcs.Create("Metal Vault", 'D', 0, 7, 26, 7);//1
	Tunnel.Npcs.Group[2].Dialog = { "You tried to open the vault.", "You need a key to open this vault." };

	//Trampas
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 13, 5);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 13, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 14, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 15, 7);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 16, 7);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 17, 7);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 18, 7);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 18, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 18, 5);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 21, 8);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 21, 7);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 21, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 22, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 23, 6);
	Tunnel.Traps.Create("Game Over!", ' ', 0, 0, 23, 7);

	for (int i = 0; i < Tunnel.Traps.Group.size(); i++)
	{
		Tunnel.Traps.Group[i].Dialog = { "You slipped and fell in to the hole.", "You were falling for a long time,\n contemplating your mistake.", "You died the instant your body hit\n the ground.", "Game Over" };
	}
}



int main()
{
	Load_Outside();
	Load_House();
	Load_Tunnel();

	string CurrentMap = Outside.Name;
	string Mes = " ";
	bool EndGame = false;

	Player.position.Set(20, 4);//DELETE

	while (!EndGame)
	{
		if (CurrentMap == Outside.Name)
		{
			Outside.Display();
			Outside.ShowPlayerPosition = true;

			//Puerta de la casa
			if (Outside.Npcs.Group[1].Interacted)
			{
				CurrentMap = House.Name;
				Player.position.Set(21,6);
				Outside.Npcs.Group[1].Interacted = false;
			}
			//Arbol
			else if (Outside.Npcs.Group[0].Interacted && Player.GetItem("Axe") && !Player.GetItem("Wood"))
			{
				Outside.Npcs.Group[0].Dialog = { "Just a tree.." };
				House.Npcs.Group[1].Dialog = { "Great! Good work!", "[You give wood]", "Thank you so much.", "Here, use this key to open\n the metal door on the tunnel.", "I use to work in the mines.", "Hope you find what your looking for." };
				Player.AddItem("Wood");
				House.Npcs.Group[1].Interacted = false;
			}
			//Entrada a cueva
			else if (Outside.Npcs.Group[2].Interacted)
			{
				CurrentMap = Tunnel.Name;
				Player.position.Set(11, 7);
				Outside.Npcs.Group[2].Interacted = false;
			}
		}
		else if (CurrentMap == House.Name)
		{
			House.Display();
			House.ShowPlayerPosition = true;

			if (House.Npcs.Group[1].Interacted && !Player.GetItem("Axe"))
			{
				Player.AddItem("Axe");
				Outside.Npcs.Group[0].Dialog = { "[You cut a lots of trees]", "[You finally received wood]" };
				Tunnel.Npcs.Group[1].Dialog = { "[You use Axe]", "[You remove all the debris]" };
				Outside.Npcs.Group[0].Interacted = false;
				Tunnel.Npcs.Group[1].Interacted = false;
			}
			else if (House.Npcs.Group[1].Interacted && Player.GetItem("Wood"))
			{
				Player.RemoveItem("Wood");
				House.Npcs.Group[1].Dialog = { "Lets mine, lets craft!", "That what we use to say in my time."};
				Tunnel.Npcs.Group[2].Dialog = { "[You use Key]", "[The metal door opens]" };
				Player.AddItem("Key");
				Tunnel.Npcs.Group[2].Interacted = false;
			}
			else if(House.Npcs.Group[0].Interacted)
			{
				CurrentMap = Outside.Name;
				Player.position.Set(27, 4);
				House.Npcs.Group[0].Interacted = false;
			}
		}
		else if (CurrentMap == Tunnel.Name)
		{
			Tunnel.Display();
			Tunnel.ShowPlayerPosition = true;

			//Escombros
			if (Tunnel.Npcs.Group[1].Interacted && Player.GetItem("Axe"))
			{
				Tunnel.Npcs.Group[1].position.Set(-1, -1);
			}
			//Puerta de Metal
			if (Tunnel.Npcs.Group[2].Interacted && Player.GetItem("Key"))
			{

				Mes = "[Good Ending] You find a vault full of gold, letting you live a peaceful life!";
				EndGame = true;
			}
			//Puerta de entrada
			if (Tunnel.Npcs.Group[0].Interacted)
			{
				CurrentMap = Outside.Name;
				Player.position.Set(36,6);
				Tunnel.Npcs.Group[0].Interacted = false;
			}

			//Al obtener los objetos
			if (Player.GetItem("Axe"))
			{
				Tunnel.Npcs.Group[2].Interacted = false;
				
			}
			if (Tunnel.Traps.AnyInteracted())
			{
				EndGame = true;
			}
		}
	}
	cout << Mes << endl;
	cout << "\nThanks for playing!!" << endl;
}

//Verifica la respuesta entrada por el USUARIO.
int InputCheck_INT(string message = "\nTry again: ")
{
	string input = "";
	string number = "1234567890";
	int result = 0;

	cout << message;
	getline(cin, input);

	while (input.find_first_not_of(number) != string::npos || input.empty() || input[0] == '0')
	{
		cout << "\n\n  Invalid Input!\n\n" << message;
		getline(cin, input);
	}

	stringstream(input) >> result;
	return result;
}

/* NEGRO: 0, AZUL: 1, VERDE: 2, CIAN: 3, ROJO: 4, MAGENTA: 5
	 MARRON: 6, GRIS CLARO = 7, GRIS OSCURO = 8 AZUL CLARO = 9
	 VERDE CLARO = 10, CIAN CLARO: 11, ROJO CLARO: 12
	 MAGENTA CLARO = 13, AMARILLO = 14, BLANCO BRILLANTE:15*/
void Text_Color(int SetText, int SetBack = 0)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), SetText | SetBack * 16);
}