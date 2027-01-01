package body Type_Rules is
   function Can_Assign (Target, Source : Value_Type) return Boolean is
   begin
      return Target = Source;
   end Can_Assign;
   function Can_Add (Left, Right : Value_Type) return Boolean is
   begin
      return Left = I32 and then Right = I32;
   end Can_Add;
end Type_Rules;
