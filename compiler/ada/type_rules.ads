package Type_Rules is
   type Value_Type is (I32, Bool, String_Type, Unit);
   function Can_Assign (Target, Source : Value_Type) return Boolean;
   function Can_Add (Left, Right : Value_Type) return Boolean;
end Type_Rules;
