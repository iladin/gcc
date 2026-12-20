       IDENTIFICATION DIVISION.
       PROGRAM-ID. PTV.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 T.
          05 N PIC 9 OCCURS 3.
       01 I PIC 9.
       01 C PIC 99 VALUE 0.
       PROCEDURE DIVISION.
           MOVE 1 TO N(1) MOVE 4 TO N(2) MOVE 7 TO N(3)
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > 3
               PERFORM N(I) TIMES
                   ADD 1 TO C
               END-PERFORM
           END-PERFORM
           DISPLAY C
           STOP RUN.
