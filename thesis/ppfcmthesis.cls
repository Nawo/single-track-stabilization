%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%% LateX class for Bachelor's & Master's Thesis %%
%% Simplified version                          %%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

\NeedsTeXFormat{LaTeX2e}[1995/12/01]
\ProvidesClass{ppfcmthesis}

% Declare bachelor thesis switch.
\newif\if@ppbachelor\@ppbachelorfalse

\DeclareOption{bachelor}
   {\@ppbachelortrue}

\ExecuteOptions{a4paper,pl,11pt,oneside,final}
\DeclareOption*{\PassOptionsToClass{\CurrentOption}{memoir}}
\ProcessOptions\relax
\LoadClass{memoir}

\RequirePackage{babel}
\newif\if@pppolish
\iflanguage{polish}{\@pppolishtrue}{\@pppolishfalse}

\if@pppolish
  \selectlanguage{polish}
  \RequirePackage{indentfirst}
  \addto\captionspolish{\renewcommand{\bibname}{Bibliografia}}   
\else
  \selectlanguage{english}
\fi

\RequirePackage{graphicx}
\RequirePackage{setspace}
\RequirePackage{booktabs}

\ifpdf
  \DeclareGraphicsExtensions{.pdf,.png,.jpg}
\else
  \DeclareGraphicsExtensions{.eps}
\fi

\RequirePackage{fancyvrb}
\RequirePackage{url}
\RequirePackage{nameref}
\RequirePackage{varioref}

\ifpdf
  \usepackage[unicode,linktocpage,bookmarks]{hyperref}
\else
  \usepackage[dvips,unicode,linktocpage,bookmarks]{hyperref}
\fi
\hypersetup{
  pdffitwindow=true,
  bookmarksnumbered=true,
  bookmarksopen=true,
  colorlinks=true,
  pdfpagelayout=SinglePage,
  pdfpagemode=UseOutlines,
  pdfstartview=Fit,
  linkcolor=black,
  citecolor=black,
  anchorcolor=black,
  filecolor=black,
  menucolor=black,
  urlcolor=black,
  pdftitle={},
  pdfauthor={},
  pdfkeywords={}
}

% Emulate setspace package for older versions of memoir.
\ifx\undefined\SingleSpacing
  \RequirePackage{setspace}
  \newcommand{\SingleSpacing}{\singlespacing}
\fi
\ifx\undefined\OnehalfSpacing
  \newcommand{\OnehalfSpacing}{\onehalfspacing}
\fi

%--------------------------------------
% Strona tytułowa
%--------------------------------------

\aliaspagestyle{title}{empty}
\date{}
\newcommand{\ppsupervisor}[1]{\def\@ppsupervisor{#1}}
\newcommand{\ppyear}[1]{\def\@ppyear{#1}}

\newcommand{\authortitle}[1]{\def\@authortitle{#1}}

\setlength{\droptitle}{0cm}

\preauthor{\begin{center}\large\@authortitle}
\postauthor{\end{center}}

\renewcommand{\maketitlehooka}{%
  \begin{center}
  \if@pppolish
    \includegraphics[width=\textwidth]{wit/sygnet-pp.eps} \\
    WYDZIA{\L} AUTOMATYKI, ROBOTYKI I ELEKTROTECHNIKI\\
  \else
    \includegraphics[width=\textwidth]{wit/sygnet-pp-eng.eps} \\
    FACULTY OF COMPUTING AND TELECOMMUNICATION\\
    Institute of Computing Science
  \fi
  \end{center}}

\pretitle{\vspace{4cm}\begin{center}%
  \if@pppolish%
    \if@ppbachelor 
       Praca inżynierska
    \else 
       Praca magisterska
    \fi
  \else
    \if@ppbachelor 
      Bachelor's thesis
    \else 
      Master's thesis
    \fi
  \fi\par\vspace{1cm}\Large\bfseries\MakeUppercase}
\posttitle{\end{center}}

\newcommand{\album}[1]{\unskip ,~#1}
\renewcommand{\and}{\\}

\renewcommand{\maketitlehookb}{\vspace{1cm}}

\renewcommand{\maketitlehookc}{\vfill\begin{center}
  \if@pppolish
    Promotor\\\@ppsupervisor
  \else
    Supervisor\\\@ppsupervisor
  \fi\end{center}
  \vspace{2cm}\begin{center}POZNA\'N \@ppyear\end{center}
}

%--------------------------------------
% Spis treści i marginesy
%--------------------------------------

\setcounter{tocdepth}{3}
\maxtocdepth{subsubsection}
\maxsecnumdepth{subsubsection}

\setstocksize{297mm}{210mm}
\settrimmedsize{297mm}{210mm}{*}
\settrims{0pt}{0cm}
\setlrmarginsandblock{3cm}{3cm}{*}
\checkandfixthelayout

\setmarginnotes{6pt}{50pt}{\onelineskip}
\setheadfoot{\onelineskip}{2\onelineskip}
\setheaderspaces{*}{2\onelineskip}{*}
\OnehalfSpacing

\changecaptionwidth
\captionwidth{.9\linewidth}
\captionnamefont{\footnotesize\scshape}
\captiontitlefont{\footnotesize}

%--------------------------------------
% Proste makra
%--------------------------------------

\newcommand{\termdef}[1]{\emph{#1}}
\newcommand{\acronym}[1]{\emph{\MakeUppercase{#1}}}

\newcommand{\definicja}[1]{\termdef{#1}}
\newcommand{\akronim}[1]{\acronym{#1}}
\newcommand{\english}[1]{ang.~\emph{#1}}

\endinput
