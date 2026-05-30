#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/physics_common.h"
#include "../include/physicists.h"

Physicist physicists[] = {
    {1,"Isaac Newton","1643","1727","English","Physics,Math","Universal gravitation, 3 laws of motion, co-invented calculus",
     "\"If I have seen further, it is by standing on the shoulders of giants.\"","Founded classical mechanics; dominated science for 300 years."},
    {2,"Albert Einstein","1879","1955","German-American","Theoretical Physics","Theory of Relativity, E=mc², photoelectric effect",
     "\"Imagination is more important than knowledge.\"","Revolutionized space, time, gravity. Nobel Prize 1921."},
    {3,"Niels Bohr","1885","1962","Danish","Quantum Physics","Bohr model of atom, complementarity principle",
     "\"An expert is a person who has made all the mistakes that can be made in a very narrow field.\"","Pioneered quantum theory. Nobel 1922."},
    {4,"Richard Feynman","1918","1988","American","Quantum Physics","QED, Feynman diagrams, path integrals",
     "\"What I cannot create, I do not understand.\"","Made quantum electrodynamics comprehensible. Nobel 1965."},
    {5,"Galileo Galilei","1564","1642","Italian","Astronomy,Physics","Heliocentrism, laws of motion, telescope improvements",
     "\"The universe is written in the language of mathematics.\"","Father of modern science and observational astronomy."},
    {6,"James Clerk Maxwell","1831","1879","Scottish","EM,Physics","Maxwell's equations unifying electricity and magnetism",
     "\"The only laws of matter are those which our minds fabricate.\"","Unified light, electricity, magnetism. One of greatest physicists."},
    {7,"Max Planck","1858","1947","German","Quantum Physics","Quantum theory, Planck constant, blackbody radiation",
     "\"A scientific truth does not triumph by convincing its opponents.\"","Founded quantum mechanics. Nobel 1918."},
    {8,"Erwin Schrodinger","1887","1961","Austrian","Quantum Physics","Schrodinger equation for quantum wave mechanics",
     "\"The task is not to see what has never been seen.\"","Wave mechanics formulation. Nobel 1933. Famous cat thought experiment."},
    {9,"Werner Heisenberg","1901","1976","German","Quantum Physics","Uncertainty principle, matrix mechanics",
     "\"Not only is the Universe stranger than we think, it is stranger than we can think.\"","Fundamental limitation on measurement. Nobel 1932."},
    {10,"Marie Curie","1867","1934","Polish-French","Radioactivity","Discovery of radium and polonium, isolation of radioactive isotopes",
     "\"Nothing in life is to be feared, it is only to be understood.\"","First woman Nobel winner. Nobel Physics 1903, Chemistry 1911."},
    {11,"Stephen Hawking","1942","2018","British","Cosmology","Hawking radiation, black hole thermodynamics, singularity theorems",
     "\"The greatest enemy of knowledge is not ignorance, it is the illusion of knowledge.\"","Unified GR and QM for black holes. A Brief History of Time."},
    {12,"Enrico Fermi","1901","1954","Italian-American","Nuclear Physics","First nuclear reactor (Chicago Pile-1), Fermi paradox",
     "\"If an experiment works, something has gone wrong.\"","Built first nuclear reactor. Nobel 1938."},
    {13,"Michael Faraday","1791","1867","English","EM,Chemistry","Electromagnetic induction, electric motor, generator",
     "\"Nothing is too wonderful to be true if it be consistent with the laws of nature.\"","Experimental genius. Invented generator and motor concepts."},
    {14,"Paul Dirac","1902","1984","British","Quantum Physics","Dirac equation predicting antimatter, quantum field theory",
     "\"The underlying physical laws necessary for the mathematical theory of a large part of physics are completely known.\"","Predicted antimatter. Nobel 1933."},
    {15,"Johannes Kepler","1571","1630","German","Astronomy","Three laws of planetary motion, elliptical orbits",
     "\"The diversity of the phenomena of nature is so great.\"","Proved heliocentric model. Kepler's laws foundation for Newton."},
    {16,"Nikola Tesla","1856","1943","Serbian-American","Electrical Engineering","AC induction motor, Tesla coil, wireless transmission",
     "\"The present is theirs; the future, for which I really worked, is mine.\"","Pioneered AC electrical systems. 700+ patents."},
    {17,"Lise Meitner","1878","1968","Austrian-Swedish","Nuclear Physics","Nuclear fission theory, protactinium discovery",
     "\"Science makes people reach selflessly for truth and objectivity.\"","Co-discovered nuclear fission. Meitnerium named after her."},
    {18,"Ernest Rutherford","1871","1937","New Zealander","Nuclear Physics","Nuclear model of atom, discovered proton, alpha/beta radiation",
     "\"All science is either physics or stamp collecting.\"","Discovered nucleus. First to split atom. Nobel 1908 (Chemistry)."},
    {19,"Edwin Hubble","1889","1953","American","Astronomy","Expanding universe, Hubble's law, galaxy classification",
     "\"Equipped with his five senses, man explores the universe around him.\"","Discovered galaxies beyond Milky Way. Hubble telescope namesake."},
    {20,"Alan Turing","1912","1954","British","CS,Math,Physics","Turing machine, AI concept, Enigma code breaking",
     "\"Sometimes it is the people no one imagines anything of who do the things that no one can imagine.\"","Father of computer science and artificial intelligence."},
    {21,"Carl Sagan","1934","1996","American","Astronomy","Planetary science, exobiology, Cosmos TV series",
     "\"Somewhere, something incredible is waiting to be known.\"","Popularized science worldwide. Searched for extraterrestrial life."},
    {22,"Murray Gell-Mann","1929","2019","American","Particle Physics","Quark model of hadrons, Eightfold Way",
     "\"Think of how stupid the average person is, and realize half of them are stupider than that.\"","Developed quark model. Nobel 1969."},
    {23,"Robert Hooke","1635","1703","English","Physics,Biology","Hooke's law of elasticity, microscopy, cell discovery",
     "\"The truth is, the science of Nature has been already too long made only a work of the brain.\"","Discovered cells. Formulated elasticity theory."},
    {24,"Andre-Marie Ampere","1775","1836","French","EM","Electrodynamics, Ampere's law, solenoid theory","","Founded electrodynamics. Namesake of unit of current."},
    {25,"Wilhelm Rontgen","1845","1923","German","Physics","Discovery of X-rays","\"I did not think; I experimented.\"","First Nobel Prize in Physics 1901."},
    {26,"Lord Kelvin","1824","1907","British","Thermodynamics","Absolute temperature scale (Kelvin), transatlantic cable",
     "","Absolute zero concept. 'No new truths can be drawn from old ones.'"},
    {27,"Gustav Kirchhoff","1824","1887","German","Circuits,Spectroscopy","Kirchhoff's circuit laws, spectroscopy","","Circuit analysis and spectroscopy foundations."},
    {28,"Hendrik Lorentz","1853","1928","Dutch","SR,EM","Lorentz transformations, Lorentz force","","Preceded Einstein's special relativity. Nobel 1902."},
    {29,"Wolfgang Pauli","1900","1958","Austrian","Quantum Physics","Pauli exclusion principle, spin-statistics theorem",
     "","Fundamental principle of matter. Nobel 1945."},
    {30,"John Bardeen","1908","1991","American","Solid State Physics","Transistor invention, BCS theory of superconductivity",
     "","Only double Nobel in Physics (1956, 1972)."},
    {31,"Lev Landau","1908","1968","Soviet","Theoretical Physics","Landau levels, superfluid He theory, phase transitions",
     "","Broad contributions to condensed matter. Nobel 1962."},
    {32,"Subrahmanyan Chandrasekhar","1910","1995","Indian-American","Astrophysics","Chandrasekhar limit for white dwarfs, stellar evolution",
     "","Black hole and stellar evolution theory. Nobel 1983."},
    {33,"Roger Penrose","1931-","","British","GR,Cosmology","Penrose tiling, singularity theorems, twistor theory",
     "","Black hole singularity theorems. Nobel 2020."},
    {34,"Peter Higgs","1929-2024","","British","Particle Physics","Higgs mechanism explaining particle mass, Higgs boson",
     "","Electroweak symmetry breaking. Nobel 2013."},
    {35,"Katherine Johnson","1918-2020","","American","Astrodynamics","Orbital mechanics for NASA, Mercury/ Apollo missions",
     "","Calculated trajectory for first American in orbit. Presidential Medal of Freedom."},
    {36,"Vera Rubin","1928-2016","","American","Astronomy","Galactic rotation curves providing first dark matter evidence",
     "","Proved existence of dark matter through galaxy rotation observations."},
    {37,"Max Born","1882-1970","","German","Quantum Physics","Born rule for probability in QM, Born approximation",
     "","Statistical interpretation of quantum mechanics. Nobel 1954."},
    {38,"Emmy Noether","1882-1935","","German","Math,Physics","Noether's theorem connecting symmetry to conservation laws",
     "","One of greatest mathematicians. Fundamental theorem for modern physics."},
    {39,"John von Neumann","1903-1957","","Hungarian-American","Math,QM","von Neumann algebra, QM mathematical foundations","","Mathematical framework for quantum mechanics."},
    {40,"Claude Shannon","1916-2001","","American","Info Theory","Information theory, digital circuit design","","Founded information theory. 'The bit.'"},
    {41,"Abdus Salam","1926-1996","","Pakistani","Particle Physics","Electroweak unification with weak and EM forces",
     "","First Pakistani Nobel laureate. Nobel 1979."},
    {42,"Hans Bethe","1906-2005","","German-American","Nuclear Physics","Bethe-Weizsacker cycle explaining stellar fusion energy",
     "","Explained how stars produce energy. Nobel 1967."},
    {43,"John Wheeler","1911-2008","","American","GR,QM","Coined 'black hole' term, wormhole theory, quantum foam",
     "","Many contributions to GR. 'It from bit.'"},
    {44,"Freeman Dyson","1923-2020","","British-American","Physics,Math","Dyson sphere concept, QED convergence, Dyson series",
     "","Unified QED formulations. Wide-ranging contributions."},
    {45,"Steven Weinberg","1933-2021","","American","Particle Physics","Electroweak theory for Standard Model",
     "","Unified weak and EM forces. Nobel 1979. 'The First Three Minutes.'"},
    {46,"Sheldon Glashow","1932-","","American","Particle Physics","Electroweak theory, charm quark prediction, GUT theories",
     "","Electroweak unification with SU(2)×U(1). Nobel 1979."},
    {47,"Gerard 't Hooft","1946-","","Dutch","Particle Physics","Gauge theory renormalization","","Renormalization of Yang-Mills. Nobel 1999."},
    {48,"Edward Witten","1951-","","American","String Theory","M-theory unifying string theories","","Leading figure in modern string/M-theory."},
    {49,"Carlo Rubbia","1934-","","Italian","Particle Physics","W/Z boson discovery at CERN","","Discovered the weak force carriers. Nobel 1984."},
    {50,"Antoine Lavoisier","1743-1794","","French","Chemistry","Law of conservation of mass, oxygen discovery",
     "","Father of modern chemistry. 'Nothing is lost, nothing is created.'"},
};
int physicist_count = sizeof(physicists) / sizeof(physicists[0]);

void physicists_init(void){printf("  [PHY] %d physicists loaded.\n",physicist_count);}

int physicists_menu(void) {
    for (int i = 0; i < physicist_count; i++)
        printf("  %2d. %-25s (%s-%s)\n", i+1, physicists[i].name, physicists[i].born, physicists[i].died);
    printf("\n  0. Back\n  Choose physicist: ");
    int c; scanf("%d",&c); while(getchar()!='\n'); return c;
}

void physicists_show_bio(int choice) {
    if (choice < 1 || choice > physicist_count) return;
    Physicist *p = &physicists[choice-1];
    printf("\n  =================== %s ===================\n", p->name);
    printf("  Born: %s   Died: %s\n", p->born, p->died);
    printf("  Nationality: %s\n", p->nationality);
    printf("  Field: %s\n", p->field);
    printf("  ===================================================\n");
    printf("  Achievement: %s\n", p->achievement);
    if (p->quote[0]) printf("\n  Quote: %s\n", p->quote);
    if (p->legacy[0]) printf("\n  Legacy: %s\n", p->legacy);
    printf("  ===================================================\n");
}
