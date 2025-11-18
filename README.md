[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/EvxoT0RF)
[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=21156987)
 
# Echoes of the Fallen
 
Authors: [Rishik Pulipaka](https://github.com/rishik-pulipaka), [Larry Zhou](https://github.com/0b1ank), [Adam Truax](https://github.com/LabWork787), [Satya Prakash Kothamasu](https://github.com/Satya-PKotham18)

## Project Description
**Echoes of the Fallen** is a text based RPG game, where you can be one of the three main playable classes, Knight, Ranger or Sorcerer, each getting the option to choose one of 6 types of element to help slay the evil force. As a new warrior, you are able to journey through the goblin castle, fighting off the different goblin monsters with unique elemental powers, and end their whole regime once and for all. The game is replayable as you can face different monsters/challenges for each run. **Play now!**

### Our Why
This game is interesting to us because we are enthusiastic about making a fun text-based RPG game as they can be very entertaining but also simple. We were also inspired by Pokemon games.

### Tool and Technologies
The entirety of the project will be written in C++. We will use VS Code as our text editor, an duse Git/Github for our version control and collaboration.

### Input/Output
This is a text-based game that takes place in the client, so all input and output will take place there. The user will recieve options in the form of numbers in which they can chooose their next action. The output will be in a clean, visually appealing format that makes it easy for the reader to understand what is going on.

### Features
When starting the game, the user can choose between 3 different classes (Knight, Ranger, Sorcerer). For each one, you can choose one of 6 different elements (Water, Fire, Earth, Air, Light, Dark).

Character Attributes:
- Health
- Defense (Armor)
- Damage
- Speed
- Energy
	- Mana (Sorcerer)
	- Stamina (Knight / Ranger)
- Element Type


Character Actions:
- Attack (Type matchup multiplies damage output)
	- Neutral (Deals <Damage> amount)
	- Special (Damage scales with energy remaining)
- Defend (Damage negation scales with energy remaining)
- Heal (Health recovered scales with energy remaining) (only x amount of uses)
- Rest (Recovers energy)



The enemy:
The enemy the user will be facing are just one of three classes (randomly selected)

Each enemy will be one of three levels (Goblin Minion [Lvl1], Goblin General [Lvl2], Goblin Chief [Lvl3])

After each enemy you defeat, you get a skill point. The difficulty of the enemy you defeat determines the amount of skill points you get (Lvl1 -> 1 point, Lvl2 -> 2 points, Lvl3 -> 3 points). These skill points can be used to upgrade your attributes.

At the end, the user will fight GOD, a new character type with different attacks and stronger attributes.

### Navigation Diagram
The navigation diagram for the text-based RPG game, “Echoes of the Fallen”, follows a structured sequence of screens that guides the player through the game from start to finish. The game begins at the Start Game screen, which features a “Start Game” option for the player to continue. This then leads the player to the Main Menu screen where the player selects “New Game” to begin their game. The next screen they will be led to in the Character Selection screen, where they can select between 3 different types of playable characters, Knight, Ranger and Sorcerer. All of these playable characters come with different special abilities which they are able to choose from in the next screen, called “Element Selection”. The choices the player has in this screen are Fire, Water, Air, Earth, Light, and Dark. The player then moves into the Story Introduction, which lays out the bases and ton of what happened before in the game and what the player’s objectives are moving forward. 

The player then moves onto the Battle Sequence screen, in which the main loop of this game happens. This is where the player is presented with one of 3 types of random enemies, Goblin Minion (Lv.1), Goblin General (Lv.2), Goblin Chief (Lv.3). Each of these 3 types of Goblins have different types of powers and abilities. The player would have to beat these Goblins 5 times in a row before battling the boss. Each time a player wins against these Goblins, they are presented with a Victory Screen that shows that they won a match. Every time this happens, the player is able to Upgrade their Attributes, and Gain Skill points which can be useful later. This cycle of the player winning and upgrading their attributes and skill points occurs five times. If the player loses any one of the five battles against the Goblins, the Player Did Not Win screen will be displayed, which resets the counter to 0 wins and they will have to start all over again until they win five times in a row. Once the player beats the Goblins five times in a row, they are then moved onto the next and final battle, which is the boss battle. They fight the boss, named “GAWD”, the goblin king. GAWD is a boss with unique abilities and higher stats compared to the Goblins the player has fought with until now. Once the player has defeated the GAWD Boss Battle, the player will reach the Game Over Screen. This marks the end of the game and will display the player’s victory.

<img width="2190" height="1188" alt="image" src="https://github.com/user-attachments/assets/7019b318-f1b5-4539-9fc1-bb831a615439" />

### Screen Layouts
Screen Layouts:
This is a client-based game so all inputs will be in the form of menu options where the player inputs a number corresponding with an option.

Title screen:
	This is the starting page of the game. When the program first loads, this is what comes first. Its just a basic title screen that allows the user to play or quit
	
	Components:
	- Game title (Echoes of the Fallen)
	- "Play?"
		- 1 - Play
		- 2 - Quit

Character Setup Screens:
	This is where the player customizes their character. They choose their name, class, and type.
	
	Components:
	- "Give your character a name: "
		- Text input
	- "Select a class:"
		- 1 - Knight
		- 2 - Ranger
		- 3 - Sorcerer
	- "Select a elemental type:"
		- 1 - Water
		- 2 - Fire
		- 3 - Earth
		- 4 - Air
		- 5 - Light
		- 6 - Dark

Story Progression screens:
	This screen doesn't really have any player interaction, other than progressing through the story. This is a recurring screen throughout the entire game that just progresses the story
	
	Components:
	- "Continue?"
		- 1 - Continue
		
Battle screen:
	This is probably the most important screen. On this screen is where the actual battles take place. This is a turn based system so the user is given a multitude of options they can choose from
	
	Components:
	Player's turn menu (sub-screen):
		- Attack
			When this option is selected, the user has two types of attacks to choose from. (Another menu)
			- Neutral attack
			- Special attack
		- Defend
		- Heal
		- Rest
	
	Enemy's turn menu (sub-screen):
		When it is the enemy's turn to attack, the user does not get any options and simply waits for the enemy to make its move. Afterwards, the user is prompted to "Continue" just like in the story progression screen.
		
		- "Continue?"
			- 1 - Continue
	
	These two scenes keep alternating as long as the battle is still going on. 
	
	if the player wins the battle, they will be met with a victory screen, and then prompted to continue the game
	
	if the player loses the battle, they will be met with a defeat screen, and then prompted to quit the game
	
	
	Battle Victory (sub-screen):
	- "Victory" text
	- "Continue?"
		- 1 - Continue
	
	
	Battle Defeat (sub-screen):
	- "Defeat" text
	- "Quit?"
		- 1 Quit

End Credits screen:
	This is the final screen of the project. It doesn't do much other than have a end title card and list the contributors to the project and then end the program.
	
	Components:
	- End title
	- Credits


[Screen Layout](https://www.canva.com/design/DAG3seRb3oA/dWwjJEtX7vJLoFZKmTwmAA/edit?utm_content=DAG3seRb3oA&utm_campaign=designshare&utm_medium=link2&utm_source=sharebutton)


## Class Diagram
<img width="1781" height="1469" alt="image" src="https://github.com/user-attachments/assets/2d60731d-cdc6-4cda-ac93-266ae1cb48c7" />

### UML Class Diagram Description
**GameManager**
- Controls the main game flow. It manages the player instance, enemy creation through the EnemyFactory, and combat through the BattleSystem. It also tracks the player’s progress, echoes (skill points), and current level.


**Character (Base Class)**
 - Abstract parent class for all characters in the game. Contains shared properties like name, team, element, and stats, as well as common actions such as attacking, defending, healing, and resting. It composes the Attributes and Element classes.


**Player (Inherits Character)**
 - Represents the user-controlled hero. Includes additional attributes for class and echoes. Handles player-specific actions such as setting class stats and upgrading attributes.


**Enemy (Inherits Character)**
 - Represents enemy characters encountered in battles. Stores information about their rank and initializes stats based on difficulty level.


**Boss (Inherits Enemy)**
 - A specialized subclass of Enemy representing the final boss. Includes unique abilities, such as the specialAttack() method, to make the final battle distinct from regular encounters.


**Attributes**
 - Defines the core statistics for any character, including health, defense, damage, speed, and energy. Provides methods to retrieve and modify these values, as well as an upgrade function for skill point allocation.


**Element**
 - Represents a character’s elemental affinity. Contains the element’s type, strength, and weakness, and includes logic for determining damage multipliers based on elemental matchups.


**BattleSystem**
 - Manages the combat loop between the player and an enemy. Handles turn-based flow, attack calculations, and victory conditions.


**EnemyFactory**
 - Responsible for generating new enemies with randomized stats and assigning elements. This supports replayability and variety in encounters.



<img width="1199" height="1130" alt="image" src="https://github.com/user-attachments/assets/edc4f09f-3b0e-4f03-b843-0d2d4d3a420a" />

For the first change, I used Single Responsiblity Principle on one of our classes. Our gameManager class had too many responsiblities so I split it into two other classes. One class is rewardSystem which deals with the upgrade points and the other class is playercreation where we choose the class and the element. I got rid of some of the methods in the gameManager to slim it down. This makes our code better because our code classes have one function.

For the second change, I used open-closed principle. I removed parameters in the method in battlesystem, created a new AttackData class, and make attakc and specialattack in Character class to virtual functions. This is to make sure that battlesystem class is closed for modification and we are open for extension to adding new subclasses.

 > ## Phase III
 > You will need to schedule a check-in for the second scrum meeting with the same reader you had your first scrum meeting with (using Calendly). Your entire team must be present. This meeting will occur on week 8 during lab time.
 
 > BEFORE the meeting you should do the following:
 > * Update your class diagram from Phase II to include any feedback you received from your TA/grader.
 > * Considering the SOLID design principles, reflect back on your class diagram and think about how you can use the SOLID principles to improve your design. You should then update the README.md file by adding the following:
 >   * A new class diagram incorporating your changes after considering the SOLID principles.
 >   * For each update in your class diagram, you must explain in 3-4 sentences:
 >     * What SOLID principle(s) did you apply?
 >     * How did you apply it? i.e. describe the change.
 >     * How did this change help you write better code?
 > * Perform a new sprint plan like you did in Phase II.
 > * Make sure that your README file (and Project board) are up-to-date reflecting the current status of your project and the most recent class diagram. Previous versions of the README file should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for phase III. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for phase III, and a description of their contributions. Remember that each team member should submit the form individually.
 
> During the meeting with your reader you will discuss: 
 > * How effective your last sprint was (each member should talk about what they did)
 > * Any tasks that did not get completed last sprint, and how you took them into consideration for this sprint
 > * Any bugs you've identified and created issues for during the sprint. Do you plan on fixing them in the next sprint or are they lower priority?
 > * What tasks you are planning for this next sprint.

 
 > ## Final deliverable
 > All group members will give a demo to the reader during lab time. ou should schedule your demo on Calendly with the same reader who took your second scrum meeting. The reader will check the demo and the project GitHub repository and ask a few questions to all the team members. 
 > Before the demo, you should do the following:
 > * Complete the sections below (i.e. Screenshots, Installation/Usage, Testing)
 > * Plan one more sprint (that you will not necessarily complete before the end of the quarter). Your In-progress and In-testing columns should be empty (you are not doing more work currently) but your TODO column should have a full sprint plan in it as you have done before. This should include any known bugs (there should be some) or new features you would like to add. These should appear as issues/cards on your Project board.
 > * Make sure your README file and Project board are up-to-date reflecting the current status of your project (e.g. any changes that you have made during the project such as changes to your class diagram). Previous versions should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for this final phase. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for the final phase, and a description of their contributions. Remember that each team member should submit the form individually.
 
 ## Screenshots
 > Screenshots of the input/output after running your application
 ## Installation/Usage
 > Instructions on installing and running your application
 ## Testing
 > How was your project tested/validated? If you used CI, you should have a "build passing" badge in this README.
 
