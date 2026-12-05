# Fortune ’n Luck — Game Rules

[Русская версия](README.ru.md)

**Fortune ’n Luck** (Gamate, Bit Corporation, C1-047) is a board game for two characters. You travel around a fixed route, buy property, build houses and hotels, collect rent from your opponent, and play event cards. The game ends when one player cannot cover a bill after selling property or runs out of HP in a fight. The other player wins.

## Getting started

1. Use the D-pad to select **ENGLISH** or **CHINESE**, then press **Start**.
2. Select **1 PLAYER** to play against the computer or **2 PLAYER** to link two Gamate consoles. Press **Start** to confirm.
3. Use the D-pad to choose **Van** or **Larla**, then press **Start**. The second player gets the other character.
4. Choose $3,000, $5,000, $10,000, or $15,000 in starting cash per player, then press **Start**. Both players begin at the station with 200 HP. The player who started the game goes first.

For link play, choose a language and select **2 PLAYER** on both consoles. Press **Start** on the first console to begin. The character and starting cash selected on that console appear on both screens. Each player then uses their own controller on their turn. In Gam82P, these are the two input ports. Both players’ first turns were verified with the UMC and BIT Rev 1 BIOS revisions. [Gam82P link setup](../../docs/link.md)

## Taking a turn

The roulette screen shows the current character on the left and their current location on the right. Press **A** or **B** to spin the wheel. Wait for the marker to speed up, then press **A** or **B** again to stop it. The game ignores a second press made too early. The marker slows down and lands on a number from 1 to 6. Numbers 1–4 each occupy three sectors, while 5 and 6 each occupy two. Your piece moves automatically. Once it stops on the map, press **A** or **B** to open the space’s menu. In single-player mode the computer handles these steps on its own turn.

Use the D-pad to move the blinking cursor between icons. Press **A** or **B** to confirm.

| Icon | Action |
|---|---|
| Person at a doorway, top left | End your turn. |
| Money bag, top right | Buy land or build on an ordinary property space. At a supermarket, open the item menu. |
| Shoe, bottom left | View the current character’s HP, cash, property, and supplies. Press **A** or **B** to return. |
| Question mark, bottom right | Play a card on an event space. This icon has no effect on ordinary properties or at the station. |

The **40-space** route includes the starting station, **23 properties**, **5 fight spaces**, **3 supermarkets**, and **8 event spaces**. The order is fixed. The first six steps from the station take you through Taiwan, the Philippines, Australia, a fight space, Bangladesh, and India. Landing exactly on the station pays nothing. If at least one step remains after reaching the station, player 1 collects **$2,000** and player 2 collects **$2,100**. [Full route and prices](route.tsv)

## Property

- On an unowned property, select the money bag and confirm the blinking deed. The game deducts the price of the land and ends your turn.
- On a property you own, you can buy **one house per visit**. Once you have three houses, the next paid upgrade replaces all three with a hotel. A hotel is the final upgrade.
- A house and a hotel upgrade each cost **40%** of the land price. Australia costs $1,400, so each house and the hotel upgrade cost $560.
- When you land on your opponent’s property, the game automatically transfers rent to the owner. The land contributes **20%** of its price. Each of up to three houses adds **10%**, or a hotel adds **40%** in place of the houses. The five rent levels are **20%, 30%, 40%, 50%, and 60%**. In Australia that means $280, $420, $560, $700, and $840. The game skips rent while the owner is in jail.

### When you cannot pay

The game opens the property sale menu. Use the exit icon to cycle through eligible properties and the money bag to view the sale options. The space where you incurred the expense is excluded. The offer to your opponent is at the bottom left, and the bank’s offer is at the bottom right.

- The bank pays a fixed **50%** of the original price for undeveloped land. Each house adds **20%** of the land price, and a hotel adds **80%**.
- You can change the asking price for your opponent in **$100** increments. If they can afford it, the game transfers the property and its buildings to them and deducts that amount from their cash.
- After a sale, the game tries to collect the original payment again. If you still cannot pay, it offers to sell more property. You lose when no eligible properties remain.

## Supermarkets and fights

At a **SUPER MARKET**, select the money bag and choose an item. The items appear in this order from left to right.

| Item | Price | What you get |
|---|---:|---|
| Pistol | $500 | 6 shots |
| Dagger | $200 | 4 uses |
| Prison-release document | $800 | 1 automatic release upon arrest |

On a fight space, the retreat icon at the bottom left is selected by default. Retreating is free, preserves your HP, and ends your turn. To attack, select an action and press **A** or **B**. The menu reopens after both sides strike. You can retreat after attacking.

| Action | Position | Damage to enemy | HP lost to counterattack |
|---|---|---:|---:|
| Dagger | Top left | 2 | 3 |
| Pistol | Top right | 4 | 2 |
| Fists | Bottom right | 1 | 5 |

Each dagger or pistol attack uses one unit of stock. If you have none left, the game returns you to the menu. Enemies appear in a cycle with 5, 7, 7, 9, and 6 HP. Winning a fight earns **$800**. A defeated enemy skips its final counterattack. The game checks for exactly **0 HP**. A cartridge bug can wrap the 8-bit counter when the damage exceeds your remaining HP. In one test, taking 5 damage from a counterattack with 4 HP remaining left the player with 255 HP.

## Event cards

When you land on a space with a large **?**, choose the small **?** in the menu to play the card. The game chooses a card when it opens the screen. You can skip the effect by selecting the exit icon to end your turn. You may need to press **A** or **B** again after a cash adjustment or a short scene. **ARRESTED** automatically uses a prison-release document if you have one. Otherwise, you miss your next three turns and your opponent takes four turns in a row.

| On-screen text | Effect |
|---|---|
| TROOP COMFORTING | −$300 |
| DRUNK | −$500 |
| PRISON-RELEASE DOCUMENT | +1 document |
| STUDY HARD | +$300 |
| ATHLETIC CHAMPION | +$300 |
| SMALL BUSINESS | +$500 |
| SPEEDING | −$500 |
| OPERATE FARM | +$300 |
| PAGEANT WINNER | +$500 |
| ARRESTED | Go to jail or use one document |
| SCHOLARSHIP | +$800 |
| BURGLARY | −$800 |
| HAPPY BIRTHDAY | +$200 |
| HOSPITALZED | −$500 |
| MEND HOUSE | −$500 |
| BANK INTEREST | +$300 regardless of your balance |

## Ending the game

The winner sees **CONGRATULATION / YOU ARE A / BILLIONAIRE**. The loser sees **TRY AGAIN MATE**. In a test where the opponent went bankrupt, the game showed **BILLIONAIRE** when the winner had $3,000. Press **Start**, **A**, or **B** to return to the beginning.

[ROM addresses, verification, and analysis files (Russian)](EVIDENCE.ru.md) · [Cartridge serial and checksum in MAME’s software list](https://sources.debian.org/src/mame/0.251%2Bdfsg.1-1/hash/gamate.xml) · [Collector’s photos of the box, manual, and cartridge](https://fuji.12bit.club/gamate/games/)
