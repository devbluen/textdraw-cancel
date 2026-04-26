
#if defined _canceldraw_function
	#endinput
#endif
#define _canceldraw_function

            // Includes
#include <YSI_Coding\y_hooks>

static enum E_TEXTDRAWDATA {
    E_TEXTDRAWDATA_CREATIONS,
    E_TEXTDRAWDATA_HOVER_COLOR,
    bool:E_TEXTDRAWDATA_CHECKING,
    bool:E_TEXTDRAWDATA_RESELECT
};

static
    e_TextdrawData[MAX_PLAYERS][E_TEXTDRAWDATA]
;

forward OnPlayerTextdrawClose(playerid);

hook OnPlayerDisconnect(playerid, reason) {
    Textdraw_Reset(playerid);
    return Y_HOOKS_CONTINUE_RETURN_1;
}

hook native SelectTextDraw(playerid, hovercolor) {

    if(!Textdraw_GetReSelect(playerid)) {
        Textdraw_SetCreations(playerid, Textdraw_GetCreations(playerid) + 1);
        Textdraw_SetHoverColor(playerid, hovercolor);
    }
    continue(playerid, hovercolor);
}

hook native CancelSelectTextDraw(playerid) {
    Textdraw_SetCreations(playerid, Textdraw_GetCreations(playerid) - 1);
    Textdraw_Verify(playerid);
    continue(playerid);
}

hook OnPlayerClickTextDraw(playerid, Text:clickedid) {

    if(clickedid == INVALID_TEXT_DRAW)
        Textdraw_Verify(playerid, true);

    return Y_HOOKS_CONTINUE_RETURN_1;
}



/*

                    .oooooo..o ooooooooooooo   .oooooo.     .oooooo.   oooo    oooo  .oooooo..o 
                    d8P'    `Y8 8'   888   `8  d8P'  `Y8b   d8P'  `Y8b  `888   .8P'  d8P'    `Y8 
                    Y88bo.           888      888      888 888           888  d8'    Y88bo.      
                    `"Y8888o.       888      888      888 888           88888[       `"Y8888o.  
                        `"Y88b      888      888      888 888           888`88b.         `"Y88b 
                    oo     .d8P      888      `88b    d88' `88b    ooo   888  `88b.  oo     .d8P 
                    8""88888P'      o888o      `Y8bood8P'   `Y8bood8P'  o888o  o888o 8""88888P'  

*/

static stock Textdraw_Verify(playerid, bool:byhook = false) {

    newCheck:
    new creations = Textdraw_GetCreations(playerid);
    if(!creations || Textdraw_GetChecking(playerid)) return;

    if(byhook) {
        byhook = false; // Invalid Hook
        Textdraw_SetChecking(playerid, true);
        CallLocalFunction("OnPlayerTextdrawClose", "i", playerid);
        Textdraw_SetChecking(playerid, false);
        goto newCheck;
    }

    Textdraw_Reselect(playerid);
}

static stock bool:Textdraw_GetChecking(playerid)
    return e_TextdrawData[playerid][E_TEXTDRAWDATA_CHECKING];

static stock Textdraw_SetChecking(playerid, bool:status)
    e_TextdrawData[playerid][E_TEXTDRAWDATA_CHECKING] = status;

static stock Textdraw_GetCreations(playerid)
    return e_TextdrawData[playerid][E_TEXTDRAWDATA_CREATIONS];

static stock Textdraw_SetCreations(playerid, value)
    e_TextdrawData[playerid][E_TEXTDRAWDATA_CREATIONS] = value < 0 ? 0 : value;

static stock Textdraw_GetHoverColor(playerid)
    return e_TextdrawData[playerid][E_TEXTDRAWDATA_HOVER_COLOR];

static stock Textdraw_SetHoverColor(playerid, hovercolor)
    e_TextdrawData[playerid][E_TEXTDRAWDATA_HOVER_COLOR] = hovercolor;

static stock Textdraw_GetReSelect(playerid)
    return e_TextdrawData[playerid][E_TEXTDRAWDATA_RESELECT];

static stock Textdraw_SetReSelect(playerid, bool:status)
    e_TextdrawData[playerid][E_TEXTDRAWDATA_RESELECT] = status;

static stock Textdraw_Reselect(playerid) {
    Textdraw_SetReSelect(playerid, true);
    SelectTextDraw(playerid, Textdraw_GetHoverColor(playerid));
    Textdraw_SetReSelect(playerid, false);
}

static stock Textdraw_Reset(playerid) {

    static const e_Clear[E_TEXTDRAWDATA];
    e_TextdrawData[playerid] = e_Clear;
}