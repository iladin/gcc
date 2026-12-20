       IDENTIFICATION DIVISION.
       PROGRAM-ID. M.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 SHOW-MONEY   PIC $$$,$$$,$$9.99.
       PROCEDURE DIVISION.
           MOVE 60 TO SHOW-MONEY
           DISPLAY "before call [" SHOW-MONEY "]"
           CALL "SUBX"
           MOVE 60 TO SHOW-MONEY
           DISPLAY "after call  [" SHOW-MONEY "]"
           STOP RUN.
