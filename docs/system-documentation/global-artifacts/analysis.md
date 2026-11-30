# OO Analysis

The construction process of the domain model is based on the client specifications, especially the nouns (for _concepts_) and verbs (for _relations_) used.

## Rationale to identify domain conceptual classes
To identify domain conceptual classes, start by making a list of candidate conceptual classes inspired by the list of categories suggested in the book "Applying UML and Patterns: An Introduction to Object-Oriented Analysis and Design and Iterative Development".


### _Conceptual Class Category List_

**Business Transactions**

-
Test

---

**Transaction Line Items**

-
Test Parameter

---

**Product/Service related to a Transaction or Transaction Line Item**

-

---

**Transaction Records**

-
Test Result

---

**Roles of People or Organizations**

-
Administrator
- 
Client
- 
Clinical Chemistry Technologist
- 
Employee
- 
Medical Lab Technician
- 
Receptionist
- 
Specialist Doctor

---

**Places**

-
Chemical Laboratory
- 
Clinical Analysis Laboratory

---

**Noteworthy Events**

-

---

**Physical Objects**

-
Sample

---

**Descriptions of Things**

-
Parameter
- 
Type of Test

---

**Catalogs**

-

---

**Containers**

-

---

**Elements of Containers**

-

---

**(Other) Organizations**

-
UK Labs

---

**Other (External/Collaborating) Systems**

-
External API (Barcode Generator)

---

**Records of finance, work, contracts, legal matters**

-

---

**Financial Instruments**

-

---

**Documents mentioned/used to perform some work**

-
Lab Order
- 
Report

---


## Rationale to identify associations between conceptual classes

An association is a relationship between instances of objects that indicates a relevant connection and that is worth of remembering, or it is derivable from the List of Common Associations:

- **_
  A_** is physically or logically part of **_B_**
- **_
  A_** is physically or logically contained in/on **_B_**
- **_
  A_** is a description for **_B_**
- **_
  A_** is known/logged/recorded/reported/captured in **_B_**
- **_
  A_** uses or manages or owns **_B_**
- **_
  A_** is related with a transaction (item) of **_B_**
-
etc.


| Concept (A)                 | Association        | Concept (B) |
|------------------------|:--------------:|------------:|
| Administrator | manages | Type of Test |
| Administrator | manages | Parameter |
| Administrator | manages | Clinical Analysis Laboratory |
| Administrator | registers | Employee |
| Receptionist | registers | Client |
| Receptionist | registers | Test |
| Client | requests | Test |
| Client | presents | Lab Order |
| Lab Order | specifies | Type of Test |
| Test | is of | Type of Test |
| Test | performed at | Clinical Analysis Laboratory |
| Type of Test | measures | Parameter |
| Clinical Analysis Laboratory | supports | Type of Test |
| Test | requests | Test Parameter |
| Test Parameter | refers to | Parameter |
| Test | requires | Sample |
| Medical Lab Technician | records | Sample |
| Clinical Chemistry Technologist | records | Test Result |
| Test Result | belongs to | Test Parameter |
| Test | has | Report |
| Specialist Doctor | writes | Report |


## Domain Model

![DM.svg](svg/DM.svg)