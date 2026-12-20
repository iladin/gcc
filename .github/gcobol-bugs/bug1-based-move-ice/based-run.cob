       IDENTIFICATION DIVISION.
       PROGRAM-ID. BASEDRUN.
      * The MOVEs are generated before the ALLOCATE, so the subordinate
      * items of R have not yet been marked BASED when they are compiled.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 R BASED.
          02 F BINARY-LONG.
          02 C BINARY-CHAR.
          02 G PIC 9(4).
       PROCEDURE DIVISION.
       MAIN-LINE.
           PERFORM GET-STORAGE
           PERFORM FILL-IT
           IF F = 7 AND C = 3 AND G = 1234
               DISPLAY "BASED OK"
           ELSE
               DISPLAY "BASED WRONG " G
           END-IF
           FREE R
           STOP RUN.
       FILL-IT.
           MOVE 7 TO F
           MOVE 3 TO C
           MOVE 1234 TO G.
       GET-STORAGE.
           ALLOCATE R.
