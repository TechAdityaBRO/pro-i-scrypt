with Ada.Assertions; use Ada.Assertions;
with Identifier_Check;
procedure Test_Identifier_Check is
begin
   Assert (Identifier_Check.Is_Valid_Identifier ("alpha"));
   Assert (Identifier_Check.Is_Valid_Identifier ("_value9"));
   Assert (not Identifier_Check.Is_Valid_Identifier (""));
   Assert (not Identifier_Check.Is_Valid_Identifier ("9value"));
   Assert (not Identifier_Check.Is_Valid_Identifier ("two words"));
end Test_Identifier_Check;
