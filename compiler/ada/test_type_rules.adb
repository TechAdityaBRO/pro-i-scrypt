with Type_Rules; use Type_Rules;
procedure Test_Type_Rules is
begin
   pragma Assert (Can_Assign (I32, I32));
   pragma Assert (not Can_Assign (I32, Bool));
   pragma Assert (Can_Add (I32, I32));
   pragma Assert (not Can_Add (I32, Bool));
   pragma Assert (not Can_Add (String_Type, String_Type));
end Test_Type_Rules;
