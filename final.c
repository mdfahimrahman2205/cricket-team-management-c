#include <stdio.h>
#include <string.h>

struct Player {
    char name[50];
    int age;
    char role[20];
    int matches;
    int runs;
    int wickets;
};

#define MAX_TEAMS 10
#define MAX_PLAYERS 15

struct Player teams[MAX_TEAMS][MAX_PLAYERS];
char teamNames[MAX_TEAMS][50];
int playerCounts[MAX_TEAMS] = {0};
int teamCount = 0;
const char *filename = "team_data.txt";

int login();
void displayMenu();
void addTeam();
void addPlayer();
void viewTeams();
void updatePlayer();
void deletePlayer();
void loadFromFile();
void saveToFile();

int main() {
    loadFromFile();
    int i=login();
    if(i==1) {return 0;}
    displayMenu();
    return 0;
}

int login() {
    char username[20], password[20];
    int attempts = 3;
    while (attempts > 0) {
        printf("Enter Username: ");
        scanf("%s", username);
        printf("Enter Password: ");
        scanf("%s", password);
        if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
            printf("Login Successful!\n");
            return 0;
        } else {
            attempts--;
            printf("Wrong Credentials! Attempts left: %d\n", attempts);
        }
    }
    printf("Too many failed attempts. Exiting...\n");
    return 1;
}

void displayMenu() {
    int choice;
    while (1) {
        printf("\n=========================================================================================================================================================\n");
        printf("                                                                              CRICKET TEAM SYSTEM    \n");
        printf("===========================================================================================================================================================\n");
        printf("1. Add Team\n");
        printf("2. Add Player\n");
        printf("3. View Teams\n");
        printf("4. Update Player\n");
        printf("5. Delete Player\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 6) {
            saveToFile();
            printf("Exiting the system. Goodbye!\n");
            return;
        }

        switch (choice) {
            case 1: addTeam(); break;
            case 2: addPlayer(); break;
            case 3: viewTeams(); break;
            case 4: updatePlayer(); break;
            case 5: deletePlayer(); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    }
}

void addTeam() {
    if (teamCount >= MAX_TEAMS) {
        printf("Maximum number of teams reached!\n");
        return;
    }
    printf("Enter Team Name: ");
    scanf("%s", teamNames[teamCount]);
    playerCounts[teamCount] = 0;
    teamCount++;
    printf("Team added successfully!\n");
}

void addPlayer() {
    int teamId;
    if (teamCount == 0) {
        printf("No teams available. Add a team first.\n");
        return;
    }
    printf("Select Team ID (1-%d):\n", teamCount);
    for (int i = 0; i < teamCount; i++) {
        printf("%d. %s\n", i + 1, teamNames[i]);
    }
    scanf("%d", &teamId);
    if (teamId < 1 || teamId > teamCount) {
        printf("Invalid Team ID.\n");
        return;
    }
    teamId--;
    if (playerCounts[teamId] >= MAX_PLAYERS) {
        printf("Team is full! Cannot add more players.\n");
        return;
    }
    struct Player *player = &teams[teamId][playerCounts[teamId]];
    printf("\nEnter Player Name: ");
    scanf("%s", player->name);
    printf("Enter Player Age: ");
    scanf("%d", &player->age);
    printf("Enter Player Role: ");
    scanf("%s", player->role);
    printf("Enter Matches Played: ");
    scanf("%d", &player->matches);
    printf("Enter Total Runs: ");
    scanf("%d", &player->runs);
    printf("Enter Total Wickets: ");
    scanf("%d", &player->wickets);
    playerCounts[teamId]++;
    printf("Player added successfully!\n");
}

void viewTeams() {
    if (teamCount == 0) {
        printf("No teams available.\n");
        return;
    }
    for (int i = 0; i < teamCount; i++) {
        printf("\nTeam %d: %s\n", i + 1, teamNames[i]);
        printf("Players:\n");
        if (playerCounts[i] == 0) {
            printf("  No players in this team.\n");
        } else {
            for (int j = 0; j < playerCounts[i]; j++) {
                struct Player *player = &teams[i][j];
                printf("  Player %d: %s, Age: %d, Role: %s, Matches: %d, Runs: %d, Wickets: %d\n",
                       j + 1, player->name, player->age, player->role, player->matches, player->runs, player->wickets);
            }
        }
    }
}

void updatePlayer() {
    int teamId, playerId;
    viewTeams();
    printf("\nEnter Team ID to Update (1-%d): ", teamCount);
    scanf("%d", &teamId);
    if (teamId < 1 || teamId > teamCount) {
        printf("Invalid Team ID.\n");
        return;
    }
    teamId--;
    if (playerCounts[teamId] == 0) {
        printf("No players in this team to update.\n");
        return;
    }
    printf("Enter Player ID to Update (1-%d): ", playerCounts[teamId]);
    scanf("%d", &playerId);
    if (playerId < 1 || playerId > playerCounts[teamId]) {
        printf("Invalid Player ID.\n");
        return;
    }
    playerId--;
    struct Player *player = &teams[teamId][playerId];
    printf("\nEnter New Player Name: ");
    scanf("%s", player->name);
    printf("Enter New Player Age: ");
    scanf("%d", &player->age);
    printf("Enter New Player Role: ");
    scanf("%s", player->role);
    printf("Enter New Matches Played: ");
    scanf("%d", &player->matches);
    printf("Enter New Total Runs: ");
    scanf("%d", &player->runs);
    printf("Enter New Total Wickets: ");
    scanf("%d", &player->wickets);
    printf("Player updated successfully!\n");
}

void deletePlayer() {
    int teamId, playerId;
    viewTeams();
    printf("\nEnter Team ID to Delete Player From (1-%d): ", teamCount);
    scanf("%d", &teamId);
    if (teamId < 1 || teamId > teamCount) {
        printf("Invalid Team ID.\n");
        return;
    }
    teamId--;
    if (playerCounts[teamId] == 0) {
        printf("No players in this team to delete.\n");
        return;
    }
    printf("Enter Player ID to Delete (1-%d): ", playerCounts[teamId]);
    scanf("%d", &playerId);
    if (playerId < 1 || playerId > playerCounts[teamId]) {
        printf("Invalid Player ID.\n");
        return;
    }
    playerId--;
    for (int i = playerId; i < playerCounts[teamId] - 1; i++) {
        teams[teamId][i] = teams[teamId][i + 1];
    }
    playerCounts[teamId]--;
    printf("Player deleted successfully!\n");
}

void loadFromFile() {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous data found. Starting fresh.\n");
        return;
    }
    fscanf(file, "%d", &teamCount);
    for (int i = 0; i < teamCount; i++) {
        fscanf(file, "%s", teamNames[i]);
        fscanf(file, "%d", &playerCounts[i]);
        for (int j = 0; j < playerCounts[i]; j++) {
            struct Player *player = &teams[i][j];
            fscanf(file, "%s %d %s %d %d %d", player->name, &player->age, player->role, &player->matches, &player->runs, &player->wickets);
        }
    }
    fclose(file);
    printf("Data loaded successfully from %s.\n", filename);
}

void saveToFile() {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error saving data to file.\n");
        return;
    }
    fprintf(file, "%d\n", teamCount);
    for (int i = 0; i < teamCount; i++) {
        fprintf(file, "%s\n", teamNames[i]);
        fprintf(file, "%d\n", playerCounts[i]);
        for (int j = 0; j < playerCounts[i]; j++) {
            struct Player *player = &teams[i][j];
            fprintf(file, "%s %d %s %d %d %d\n", player->name, player->age, player->role, player->matches, player->runs, player->wickets);
        }
    }
    fclose(file);
    printf("Data saved successfully to %s.\n", filename);
}