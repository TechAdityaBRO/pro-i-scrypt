package body Identifier_Check is
   function Is_Letter (C : Character) return Boolean is
   begin
      return (C >= 'A' and C <= 'Z') or else
        (C >= 'a' and C <= 'z') or else C = '_';
   end Is_Letter;
   function Is_Digit (C : Character) return Boolean is
   begin
      return C >= '0' and C <= '9';
   end Is_Digit;
   function Is_Valid_Identifier (Text : String) return Boolean is
   begin
      if Text'Length = 0 or else not Is_Letter (Text (Text'First)) then
         return False;
      end if;
      for Index in Text'Range loop
         if not Is_Letter (Text (Index)) and then not Is_Digit (Text (Index)) then
            return False;
         end if;
      end loop;
      return True;
   end Is_Valid_Identifier;
end Identifier_Check;
