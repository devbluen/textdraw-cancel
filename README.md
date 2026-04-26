# 🫧 Textdraw Cancel
Get more precise information about deselecting and interacting with the Esc key in your textdraws.

# 📝 How to install?
1. Download textdrawCancel.inc
2. Put this Place this include inside your includes folder: `qawno/include` or `pawno/include`
3. Write `#include <textdrawCancel>` in your gamemode (.pwn) file.

# 📜 Usage Example
Every time you press ESC, this callback will be called.
```pawn
public OnPlayerTextdrawClose(playerid) {

    if(Inventory_Created(playerid))
        Inventory_Close(playerid);
        
}
```

# ⚙️ Callback
```pawn
forward OnPlayerTextdrawClose(playerid)
```

# 🍪 Dependencies
- YSI-Includes: https://github.com/pawn-lang/YSI-Includes/releases
