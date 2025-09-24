//parser_RDCP.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FALSE (0)
#define TRUE (-1)

#define TERMINAL_SYMBOL_TLEFT 1
#define TERMINAL_SYMBOL_TRIGHT 2
#define TERMINAL_SYMBOL_ADVANCE 3
#define TERMINAL_SYMBOL_GOBACK 4
#define TERMINAL_SYMBOL_IF_CRASH 5
#define TERMINAL_SYMBOL_PICKUP 6
#define TERMINAL_SYMBOL_PUTDOWN 7
#define TERMINAL_SYMBOL_Num 8
#define TERMINAL_SYMBOL_Semicolon 9
#define TERMINAL_SYMBOL_Space 10
#define TERMINAL_SYMBOL_Tab 11
#define TERMINAL_SYMBOL_EOL 12
#define TERMINAL_SYMBOL_EOF 13

#define NT_Program 1
#define NT_Instruction 2
#define NT_InstrTurn 3
#define NT_InstrAdvance 4
#define NT_InstrIfCrash 5
#define NT_InstrObject 6

/*
1) Program ::= Instruction; {Instruction;}
2) Instruction ::= InstrTurn | InstrAdvance | InstrIfCrash | InstrObject
3) InstrTurn ::= “TRIGHT" | “TLEFT"
4) InstrAdvance ::= "ADVANCE" "Num" | “GOBACK”
5) InstrIfCrash::= “IF_CRASH" Instruction
6) InstrObject ::= “PICKUP" | “PUTDOWN"
*/

struct t_token
{
    int intTokenCode;
    char *strTokenSourceCodeText;
    int intRow;
    int intColumn;
    struct t_token *ptrNext;
};
typedef struct t_token t_token;
t_token *ptrTokenList;
t_token *ptrCurrentToken; //Pointer to current token analyzed by parser

int boolParserError;

int CurrentToken(int intTSymbol)
{
    int bolRes = FALSE;

    if (ptrCurrentToken->intTokenCode == intTSymbol)
    {
        bolRes = TRUE;
    }
    else
    {
        bolRes = FALSE;
    }
    return bolRes;
}//CurrentToken

void Expect(int intTSymbol)
{
    if (CurrentToken(intTSymbol))
    {
        printf("\nSintactically OK Token=%s, Row=%d, Column=%d",
               ptrCurrentToken->strTokenSourceCodeText,
               ptrCurrentToken->intRow,
               ptrCurrentToken->intColumn);
        ptrCurrentToken = ptrCurrentToken->ptrNext;
    }//if
    else
    {
        boolParserError = TRUE;
        printf("\nSyntax Error=%s, Row=%d, Column=%d",
               ptrCurrentToken->strTokenSourceCodeText,
               ptrCurrentToken->intRow,
               ptrCurrentToken->intColumn);
    }//else
}//Expect

int CurrentTokenInFirst(int intNTSymbol)
{
    int boolRes = FALSE;

    switch(intNTSymbol)
    {
        case NT_Program:
           if (CurrentToken(TERMINAL_SYMBOL_TRIGHT )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_TLEFT  )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_ADVANCE)) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_GOBACK )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_IF_CRASH)) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_PICKUP )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_PUTDOWN)) {boolRes=TRUE; break;}
           break;
        case NT_Instruction:
           if (CurrentToken(TERMINAL_SYMBOL_TRIGHT )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_TLEFT  )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_ADVANCE)) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_GOBACK )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_IF_CRASH)) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_PICKUP )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_PUTDOWN)) {boolRes=TRUE; break;}
           break;
        case NT_InstrTurn:
           if (CurrentToken(TERMINAL_SYMBOL_TRIGHT )){boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_TLEFT  )) {boolRes=TRUE; break;}
           break;
        case NT_InstrAdvance:
           if (CurrentToken(TERMINAL_SYMBOL_ADVANCE)) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_GOBACK )) {boolRes=TRUE; break;}
           break;
        case NT_InstrIfCrash:
           if (CurrentToken(TERMINAL_SYMBOL_IF_CRASH)) {boolRes=TRUE; break;}
           break;
        case NT_InstrObject:
           if (CurrentToken(TERMINAL_SYMBOL_PICKUP )) {boolRes=TRUE; break;}
           if (CurrentToken(TERMINAL_SYMBOL_PUTDOWN)) {boolRes=TRUE; break;}
           break;
    }//switch

    return boolRes;
}//CurrentTokenInFirst

void Program();
void Instruction();
void InstrTurn();
void InstrAdvance();
void InstrIfCrash();
void InstrObject();
void parser_RDCP();
//1) Program ::= Instruction; {Instruction;}
void Program()
{
   Instruction();
   Expect(TERMINAL_SYMBOL_Semicolon);
   while(CurrentTokenInFirst(NT_Instruction))
   {
      Instruction();
      Expect(TERMINAL_SYMBOL_Semicolon);
   }
}//Program

//2) Instruction ::= InstrTurn | InstrAdvance | InstrIfCrash | InstrObject
void Instruction()
{
   if (CurrentTokenInFirst(NT_InstrTurn))
   {
	InstrTurn();
   }
   else if (CurrentTokenInFirst(NT_InstrAdvance))
   {
	InstrAdvance();
   }
   else if (CurrentTokenInFirst(NT_InstrIfCrash))
   {
	InstrIfCrash();
   }
   else //if (CurrentTokenInFirst(NT_InstrObject))
   {
	InstrObject();
   }
}//Instruction

//3) InstrTurn ::= “TRIGHT" | “TLEFT"
void InstrTurn()
{
   if (CurrentToken(TERMINAL_SYMBOL_TRIGHT))
   {
	Expect(TERMINAL_SYMBOL_TRIGHT);
   }
   else //if (CurrentToken(TERMINAL_SYMBOL_TLEFT))
   {
	Expect(TERMINAL_SYMBOL_TLEFT);
   }
}//InstTurn

//4) InstrAdvance ::= "ADVANCE" "Num" | “GOBACK”
void InstrAdvance()
{
   if (CurrentToken(TERMINAL_SYMBOL_ADVANCE))
   {
      Expect(TERMINAL_SYMBOL_ADVANCE);
      Expect(TERMINAL_SYMBOL_Num);
   } else //if (CurrentToken(TERMINAL_SYMBOL_GOBACK))
   {
      Expect(TERMINAL_SYMBOL_GOBACK);
   }
}//InstrAdvance

//5) InstrIfCrash::= “IF_CRASH" Instruction
void InstrIfCrash()
{
   Expect(TERMINAL_SYMBOL_IF_CRASH);
   Instruction();
}

//6) InstrObject ::= “PICKUP" | “PUTDOWN"
void InstrObject()
{
   if (CurrentToken(TERMINAL_SYMBOL_PICKUP))
   {
      Expect(TERMINAL_SYMBOL_PICKUP);

   } else //if (CurrentToken(TERMINAL_SYMBOL_PUTDOWN))
   {
      Expect(TERMINAL_SYMBOL_PUTDOWN);
   }
}

void parser_RDCP()
{
    boolParserError = FALSE;
    ptrCurrentToken = ptrTokenList;

    Program();
}//parser_RDCP
