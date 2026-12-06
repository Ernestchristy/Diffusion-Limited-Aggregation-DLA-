/* This program is a random walk on a 2-D lattice */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#define ROW     	80			// lattice size
#define COL    		80
#define Rmin        20
#define	rad   		Rmin+5			// radius of circle					   (used for circle points generation)
#define centre  	39	        // centre of the LATTICE                (SEED PARTICLE)
#define  LHS		0	    	//range of radius of circle on array   (used for circle points generation)
#define  RHS    	80
#define ARRSIZE 	168       // no. of  points on perimeter of circle (used for circle points generation)
#define NOP         10000		   // no. of particles launched
#define STEPS       100        // max no of steps a particle can take during a RANDOM WALK
#define Rout        centre-3


int main()
{
FILE * fp;
fp = fopen ("DLAFINAL.txt","w");				// text file  to output the co-ordinates


/******************************************** Initialising blank array and seed in the centre**********************************************/
  int lattice[ROW][COL];
  int r,c,R,Rlaunch;
    
	for(r=0; r < ROW; r++)          		  // fill the lattice with '.' (empty laatice space) 
	{
        for (c=0;c< COL;c++)
		{
            lattice[r][c]='.';
        }
    }
	
	lattice[centre][centre]= '0';		          // set the seed to be in the centre as '0'

/*********************************************** Getting points on a circle and storing them **********************************************/
   
    int xc[ARRSIZE],yc[ARRSIZE];			// initialise array to store the co-ordinates, 
											/*Array size is ARRSIZE because we get ARRSIZE no of points on the circle's perimeter.
											This has been predetermined by running this entire section as a seperate program.
											(file attatched seperately)*/

	int m=0,n=0;							// array's starting indices 
	int i,j;
	  for(i=LHS;i<RHS;i++)
	   {
	      for(j=LHS;j<RHS;j++)
		   {
			 Rlaunch=((i-centre)*(i-centre))+((j-centre)*(j-centre));				 // under root Circle formula
		     R=sqrt(Rlaunch);									 // square root function
		     if(round(R)==rad)									 // round() function so the  the co-ordinates are integers
			  {
			  	
				xc[n]=i;										 // store x co-ordinate in array
				yc[m]=j;						   				 // store y c0-ordinate in array
				n++;											 // increment array indices
				m++;
			//	printf("%d		     %d \n" ,xc[n],yc[m]);	     // prints array elements onto text file
			   }
			}
		} 
 

/***************************************** Random Walk starting from a random point on cirular perimeter ******************************************/


	int N,S,x,y,count,no_steps; 
	srand((unsigned)time(NULL));	   // needed to generate a random number every iteration using "time" as a random variable
	
	count=0;
	while(count<NOP)          //Loop for launching particles
	{
		
		
		n=rand() % ARRSIZE;				   // select a random index n,m
	    m=rand() % ARRSIZE;
	    x= xc[n];                         // select a random POINT FROM CIRCLE from array using randomly selected index
		y= yc[m];
		if (lattice[x-1][y]=='0')        // check if site neighbouring the launching booundary is occupied
		{								 // If so then launch new particle			
			continue;
		}
	    else if (lattice[x+1][y]=='0')
		{
			continue;
		} 
		else if (lattice[x][y-1]=='0')
		{
			continue;
		}
		else if (lattice[x][y+1]=='0')
		{
			continue;
		}         
	    
		no_steps=0  ;    
		while(1)
		{
			++no_steps;
			
			if (no_steps==STEPS)
			{
				break;
			}
	// Walk	    
			int move = rand() % 4;        // randomly select one out of 4 directions
			switch(move)
			{
				case 0:
					x=x+1;   
				case 1:
					x=x-1;   
				case 2:
					y=y+1;                                              
		        case 3:
					y=y-1;   
			}
			
			int temp_radius;
			temp_radius=((x-centre)*(x-centre))+((y-centre)*(y-centre));				 
			R=sqrt(temp_radius);									 
		    
			if (R>Rout)									 
			{
				break;
			}
	    
			if(no_steps==STEPS)
			{
				break;
			} 
				
			if (lattice[x+1][y]=='0')
			{
	        	if (R>Rmin)
	        	{
		            count=NOP;
		            break;
	        	}
	            else
	            {
		            lattice[x][y]='0';
		            ++count	;
	        	}
			}
			else if (lattice[x-1][y]=='0')
			{
	        	if (R>Rmin)
	        	{
		            count=NOP;
		            break;
	        	}
	            else
	            {
		            lattice[x][y]='0';
		            ++count	;
	        	}
	    	}
	        else if (lattice[x][y+1]=='0')
			{
	        	if (R>Rmin)
	        	{
		            count=NOP;
		            break;
	        	}
	            else
	            {
		            lattice[x][y]='0';
		            ++count	;
	        	}
			}
			else if (lattice[x][y-1]=='0')
			{
	        	if (R>Rmin)
	        	{
		            count=NOP;
		            break;
	        	}
	            else
	            {
		            lattice[x][y]='0';
		            ++count	;
	        	}
			}
		}
	
	}
							
    
 										//FOLLOWING SECTION NOT USED AT PRESENT
 						
/***************************************** Nearest neighbor calculation ******************************************/
 /*   
 
   
   int Four_neighbors=0, Three_neighbors=0, Two_neighbors=0, One_neighbor=0;   // counter for points having 4,3,2 or 1 neighbors
 
   for(r=0; r < ROW; r++)
   {
     for (c=0;c< COL;c++)
	   {  
	     while( lattice[r][c]=0 )                 
		  {           
          if    (lattice[++r][c]==0      &&     lattice[--r][c]==0     &&  lattice[r][c++]==0     &&   lattice[r][c--]==0 )		
//Four neighbors:     up=blocked                 down=blocked                right=blocked               left=blocked
// checks whether all four directions are blocked, only then executes loop
				{                  
                 ++Four_neighbors;
				 break;  							
				}
         else if (lattice[++r][c]==0    &&  lattice[--r][c]==0    &&  lattice[r][c++]==0    &&  lattice[r][c--]==' '  ||
				  lattice[++r][c]==0    &&  lattice[--r][c]==0    &&  lattice[r][c++]==' '  &&  lattice[r][c--]==0    ||
				  lattice[++r][c]==0    &&  lattice[--r][c]==' '  &&  lattice[r][c++]==0    &&  lattice[r][c--]==0    ||
				  lattice[++r][c]==' '  &&  lattice[--r][c]==0    &&  lattice[r][c++]==0    &&  lattice[r][c--]==0
				)
//Three neighbors:     up=empty                down=blocked            right=blocked               left=blocked   
//checks  if atleast one place is empty, only then executes loop    		
				{                
                 ++Three_neighbors;
				 break;							
				}
		 else if (lattice[++r][c]==' ' 	&& 	lattice[--r][c]==' '  &&  lattice[r][c++]==0 	&&  lattice[r][c--]==0	  ||
		          lattice[++r][c]==0 	&& 	lattice[--r][c]==' '  &&  lattice[r][c++]==' '  &&  lattice[r][c--]==0	  ||
				  lattice[++r][c]==0 	&& 	lattice[--r][c]==0 	  &&  lattice[r][c++]==' '  &&  lattice[r][c--]==' '  ||
				  lattice[++r][c]==' '  && 	lattice[--r][c]==0 	  &&  lattice[r][c++]==0    &&  lattice[r][c--]==' '  ||
				  lattice[++r][c]==' '  && 	lattice[--r][c]==0 	  &&  lattice[r][c++]==' '  &&  lattice[r][c--]==0 	  ||
				  lattice[++r][c]==0 	&& 	lattice[--r][c]==' '  &&  lattice[r][c++]==0    &&  lattice[r][c--]==' '
				)
//Two neighbors:
				{                
                 ++Two_neighbors;
				 break;							
				}
         else if (lattice[++r][c]==0 	&&  lattice[--r][c]==' '  &&  lattice[r][c++]==' '  && lattice[r][c--]==' '   ||
         		  lattice[++r][c]==' '  &&  lattice[--r][c]==0 	  &&  lattice[r][c++]==' '  && lattice[r][c--]==' '   ||
         		  lattice[++r][c]==' '  &&  lattice[--r][c]==' '  &&  lattice[r][c++]==0	&& lattice[r][c--]==' '   ||
         		  lattice[++r][c]==' '  &&  lattice[--r][c]==' '  &&  lattice[r][c++]==' '  && lattice[r][c--]==0 
				)
//One neighbor
				{                
                 ++One_neighbor;
				 break;							
				}           
        	}
    	}
	}

/*
/************************************************** Print Walk and number of nearest neighbours *****************************************/	
/*   
    printf("%i particles have four neighbours \n",Four_neighbors);
    printf("%i particles have four neighbours\n",Three_neighbors);
    printf("%i particles have four neighbours\n",Two_neighbors);
    printf("%i particles have four neighbours\n",One_neighbor);
    
    printf(" The DLA cluster has  bbeen displayed below \n");
*/
												//ABOVE SECTION NOT USED AT PRESENT

     
	 
	 
	    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");


	for(r=0; r < ROW; r++)                                	    //print all the elements in the lattice             
	{
        for (c=0;c< COL;c++)
		{
        //	if(lattice[r][c]='0')                               //loop required for  printing co ordinates
        //	{
        	  //printf("%i 	    %i \n",r,c);                   //PRINTS CO ORDINATES ON SCEEN
		      printf("%c ",lattice[r][c]);                     //PRINTS aWHOLE LATTICE ON SCREEN
        //   fprintf(fp,"%i	    %i \n",r,c);                   // PRINTS CO ORDINATES ONTO TXT FILE
       	//	}
        }
        printf("\n");
    }
   fclose (fp);
    return 0;
}


