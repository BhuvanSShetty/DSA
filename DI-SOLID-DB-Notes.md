# Dependency Injection, SOLID & Database Design — Notes

A plain-language guide to the concepts, built from real examples (a bill-splitting app).

---

## Part 1: Dependency Injection (DI)

### The core idea, in one line

> Instead of a class/function **creating** what it needs, something else **gives** it what it needs.

### The coffee analogy

- **Without DI:** You are the coffee machine. You grow the beans, build the grinder, boil the water, make the cup — every single time.
- **With DI:** Someone just *hands* you a cup of coffee. You don't know or care how it was made. You just use it.

That's it. That's the whole idea. Everything else is details on top of this.

### What it looks like in code

**Without DI** — the class builds its own dependency:

```typescript
class OrderService {
  private db = new PostgresDatabase(); // created internally

  placeOrder(order) {
    this.db.save(order);
  }
}
```

**With DI** — the dependency is handed in from outside:

```typescript
class OrderService {
  constructor(private db: IDatabase) {} // received, not created

  placeOrder(order) {
    this.db.save(order);
  }
}

// Wiring happens OUTSIDE the class
const service = new OrderService(new PostgresDatabase());
```

### Why bother? Two real, everyday reasons

1. **Testing.** If `OrderService` creates its own real database connection, you need a *real* database running just to test it — slow, flaky, annoying. If the database is injected, you can hand it a **fake** database in tests instead.

2. **Swapping implementations.** If your company switches from Postgres to MongoDB, and `OrderService` built its own `PostgresDatabase` internally, you'd have to edit `OrderService`'s code. If it was injected, you just hand it a different implementation — `OrderService` itself never changes.

### DI doesn't need a class, or a framework

Plain functions can do DI too — just pass dependencies as parameters instead of creating them inside:

```typescript
async function loginHandler(db: IDatabase, emailer: IEmailer, req, res) {
  const user = await db.findUserByEmail(req.body.email);
  // ...
}

// wire it up
app.post('/login', (req, res) => loginHandler(db, emailer, req, res));
```

This is **still DI** — no classes, no decorators, no container required.

### DI in React (frontend)

React doesn't use constructor-based DI (no classes usually), but the same idea shows up as:

**1. Props** — the most common form of DI in React:

```tsx
// Bad — creates its own dependency
function UserCard() {
  const user = fetchUser();
  return <div>{user.name}</div>;
}

// DI — receives data from outside
function UserCard({ user }: { user: User }) {
  return <div>{user.name}</div>;
}
```

**2. Context** — for when many components need the same thing, without passing props through every level:

```tsx
const NotifierContext = createContext<INotifier | null>(null);

// Injected at the top
<NotifierContext.Provider value={new EmailSender()}>
  <App />
</NotifierContext.Provider>

// Received deep in the tree
function SomeButton() {
  const notifier = useContext(NotifierContext);
  return <button onClick={() => notifier?.send("clicked!")}>Notify</button>;
}
```

Same underlying idea — "receive, don't create" — just done through props/Context instead of a constructor.

### What is `@Injectable()`? (Angular / NestJS)

It's just a **decorator** — a label stuck above a class. It's not magic, it's a marker that says:

> "Framework, this class is allowed to be automatically created and handed to whoever needs it."

```typescript
@Injectable()
class EmailSender {
  send(message: string) { console.log(message); }
}
```

Why is it needed at all? Because in big apps, wiring hundreds of dependencies by hand (`new X(new Y(new Z()))`) gets exhausting. Frameworks built **containers** that auto-wire everything — but the container needs to know which classes it's allowed to create automatically. `@Injectable()` is that permission slip.

**You don't need this to understand or use DI.** Plain constructor injection (shown above) already *is* DI. Decorators are just one framework's way of automating the wiring step — optional tooling, not a required concept.

### Recommended, practical project structure (no framework needed)

```
src/
├── db.ts                  ← create real db/emailer instances ONCE here (composition root)
├── handlers/
│   └── auth.handler.ts    ← business logic, takes dependencies as parameters
├── routes/
│   └── auth.routes.ts     ← app.post(...) wiring, injects real dependencies
└── server.ts              ← creates the app, mounts routes
```

- **`db.ts`** — the only file that creates real objects (`new PostgresDatabase()`).
- **`handlers/`** — pure logic, receives what it needs, knows nothing about Postgres/Express specifically. This is what you unit test.
- **`routes/`** — connects a URL to a handler, injecting the real dependencies.
- **`server.ts`** — just boots everything.

If tomorrow you switch databases, you edit **one line** in `db.ts`. Nothing else changes.

---

## Part 2: The OOP Concepts Behind DI

DI isn't a totally separate trick — it's built entirely on these four ideas.

### 1. Encapsulation

Hiding internal details behind a clean interface. `OrderService` doesn't need to know *how* `PostgresDatabase` connects or retries — it just calls `.save()` and trusts it works.

### 2. Abstraction (interfaces)

Separating **what** something does from **how** it does it. An interface is like a contract or job description:

```typescript
interface IDatabase {
  save(order): void;
}
```

It doesn't say *how* to save — no SQL, no connection logic. Just a promise: "whoever implements me has a `save` method."

### 3. `implements` — a class fulfilling a contract

```typescript
class PostgresDatabase implements IDatabase {
  save(order) { /* postgres-specific code */ }
}
```

`implements IDatabase` tells the compiler: "I guarantee I have every method this interface requires." If you forget a method, TypeScript catches it immediately — before you even run the code.

> **TS quirk:** unlike C#/Java, TypeScript doesn't strictly *require* the `implements` keyword to be compatible (this is called **structural typing** — if the shape matches, it counts). Writing `implements` anyway is good practice: it documents intent and gives clearer error messages.

### 4. Polymorphism

The payoff of abstraction: the *same line of code* behaves differently depending on which actual object was passed in.

```typescript
function notifyAdmin(notifier: INotifier, message: string) {
  notifier.send(message); // works no matter which class was passed in
}

notifyAdmin(new EmailSender(), "server down"); // sends email
notifyAdmin(new SmsSender(), "server down");   // sends SMS
```

No `if/else` checking "which type am I" — the code just trusts the contract.

### How they chain together into DI

```
Abstraction (define a contract, e.g. IDatabase)
      ↓
Multiple classes implement it (Postgres, MySQL, Fake)
      ↓
Polymorphism lets code use any of them interchangeably
      ↓
Encapsulation means the caller doesn't need to know internals
      ↓
Dependency Injection = hand in the specific implementation
      from OUTSIDE, instead of creating it internally
```

### The Dependency Inversion Principle (the formal name)

> High-level modules (business logic, like `OrderService`) should not depend on low-level modules (technical detail, like `PostgresDatabase`). Both should depend on abstractions.

**Without it:**
```
OrderService  →  PostgresDatabase   (business logic tightly chained to a technical detail)
```

**With it:**
```
OrderService  →  IDatabase  ←  PostgresDatabase   (both point to a shared contract)
```

This is why it's called "inversion" — the usual direction of dependency gets flipped/broken, and both sides depend on the interface instead of each other.

### Inversion of Control (IoC)

Normally, a class **controls** creating its own dependencies. With DI, that control is taken away and given to something else (a "composition root," or an automated container). This is why DI containers are sometimes called **IoC containers**.

---

## Part 3: SOLID Principles

Five principles for writing maintainable object-oriented code.

### S — Single Responsibility Principle
**A class should have only one reason to change.**

```typescript
// Bad — does two unrelated jobs
class User {
  save() { /* database logic */ }
  sendWelcomeEmail() { /* email logic */ }
}

// Good — split by responsibility
class UserRepository { save(user) { /* ... */ } }
class EmailService { sendWelcomeEmail(user) { /* ... */ } }
```

### O — Open/Closed Principle
**Open for extension, closed for modification.** You should be able to add new behavior without editing existing, tested code.

```typescript
interface Shape { area(): number; }

class Circle implements Shape { area() { /* ... */ } }
class Square implements Shape { area() { /* ... */ } }

function calculateArea(shape: Shape) { return shape.area(); }
// Adding a new shape (Triangle) means ZERO changes to calculateArea()
```

### L — Liskov Substitution Principle
**Subclasses should be usable anywhere their parent is expected, without breaking things.** A subclass shouldn't secretly change behavior the caller relies on (classic example: `Square extends Rectangle` breaks this, because setting width/height independently no longer works as expected).

### I — Interface Segregation Principle
**Don't force a class to implement methods it doesn't need.** Prefer several small, focused interfaces over one giant one.

```typescript
// Bad — RobotWorker forced to implement eat(), which makes no sense for it
interface Worker { work(): void; eat(): void; }

// Good — split into focused interfaces
interface Workable { work(): void; }
interface Eatable { eat(): void; }

class RobotWorker implements Workable { work() { /* ... */ } }
class HumanWorker implements Workable, Eatable { work() {} eat() {} }
```

### D — Dependency Inversion Principle
**Depend on abstractions, not concrete implementations.** This is the principle that DI (dependency injection) is the practical technique for.

```typescript
class NotificationService {
  constructor(private notifier: INotifier) {} // depends on the interface, not a specific class
}
```

### Quick summary table

| Letter | Principle | One-line idea |
|---|---|---|
| S | Single Responsibility | One class, one job |
| O | Open/Closed | Add new code, don't edit old code |
| L | Liskov Substitution | Subclasses shouldn't break parent's promises |
| I | Interface Segregation | Small, focused interfaces over bloated ones |
| D | Dependency Inversion | Depend on abstractions, not concrete implementations |

---

## Part 4: Database Design Principles

### The single most important question

For **every** piece of data, keep asking:

> **"Can there be more than one of this, attached to the same parent?"**

- No → it's a **column**.
- Yes → it needs its **own table**.

### What "parent" means

**Parent = the "one" side of a one-to-many relationship** — the thing that owns/contains the other thing. The **child** table stores a foreign key pointing back to its parent.

```
Bill (parent, 1)
  │
  ├──> BillItem (child, many)   -- each item row stores bill_id
  ├──> BillSplit (child, many)  -- each split row stores bill_id
  └──> Comment (child, many)    -- each comment row stores bill_id
```

The foreign key **always lives on the child**, never the parent. A `Bill` row can't store a list of all its items inside itself.

**How to spot the parent in a sentence:** whichever noun has "many"/"multiple" attached to it is usually the child; the other side is the parent.

> "A bill has **many** items" → Bill = parent, Item = child

### Two questions to decide table vs. column

**Question A — Does it repeat?**
For ONE parent, could there be more than one of this thing?
- A user's email (just one) → column.
- A bill's items (could be many) → table.
- *Test:* if you'd need to cram a list like `"Pizza, Coke, Fries"` into one cell — that's your sign it needs its own table.

**Question B — Does it have its own identity/lifecycle?**
Would you ever need to look it up, edit it, or delete it, separately from its parent?
- A bill's `total_amount` → no independent identity → column.
- A bill's comments → yes, each comment can be edited/deleted on its own → table.

Usually Question A alone is enough. Question B is the backup check for ambiguous cases.

### Full rulebook

1. **One fact, one place.** Never duplicate the same value across many rows — reference it by ID instead (this is called **normalization**).
2. **Table or column?** → "Does it repeat? Does it have its own identity?"
3. **Every table needs a primary key.** Never rely on "real-world" values like email or name as identity — they can change or collide. Use a dedicated ID.
4. **Relationships need foreign keys.**
   - One-to-one → foreign key with a `UNIQUE` constraint.
   - One-to-many → foreign key on the "many" (child) side.
   - Many-to-many → a **join table** in between, with two foreign keys.
5. **Pick correct, tight data types.** Money → `DECIMAL` (not `FLOAT`/text, which cause rounding/sorting errors). Dates → `TIMESTAMP`. True/false → `BOOLEAN`.
6. **Let the database enforce rules, not just app code.** `NOT NULL`, `UNIQUE`, `CHECK`, `DEFAULT` — catches bad data even if your app has a bug, or a different app/script writes to the same DB.
7. **Decide delete behavior upfront.** If a parent row is deleted, what happens to its children?
   - `CASCADE` — delete the children too.
   - `SET NULL` — children remain, but the reference becomes null.
   - `RESTRICT` — block deleting the parent while children exist.
8. **Index what you search/filter/join on often — not everything.** Indexes speed up reads but slightly slow down writes and use extra storage, so add them deliberately.
9. **Avoid storing derived/calculated values unless deliberate.** E.g. don't store `total_price` if it's just `price * quantity` — it can go stale. Only store computed values if you've measured a real need (this tradeoff is called denormalization).
10. **Consistent naming.** Pick a convention (e.g. `snake_case` for SQL: `user_id`, `created_at`) and stick to it everywhere.

---

## Part 5: The Full Problem-Solving Playbook

Use this sequence whenever a new problem statement arrives.

### Step 1 — Extract nouns and verbs
Read the requirements and underline:
- **Nouns** → candidate tables (User, Bill, Item, Comment...)
- **Verbs** → candidate relationships/actions (creates, splits, owns...)

### Step 2 — For each noun: table or column?
Apply: *"Does it repeat for its parent? Does it have its own identity?"*

### Step 3 — Determine relationship types
For every pair of related tables, ask "how many of A relate to how many of B?"

| Relationship | Signal phrase | Modeled as |
|---|---|---|
| One-to-one | "each X has exactly one Y" | FK with `UNIQUE` |
| One-to-many | "X has many Y" | FK on the child (many) side |
| Many-to-many | "X can have many Y, and Y can have many X" | Join table, two FKs |

### Step 4 — Assign primary keys and foreign keys
Every table gets its own primary key. Every child gets a foreign key pointing to its parent.

### Step 5 — List attributes and pick types
Choose tight, correct data types for every column.

### Step 6 — Add constraints
`NOT NULL`, `UNIQUE`, `CHECK`, `DEFAULT` — wherever the data has a rule that must always hold.

### Step 7 — Decide delete behavior
`CASCADE`, `SET NULL`, or `RESTRICT` for every foreign key.

### Step 8 — Sketch the schema before writing SQL
Draw the tables and arrows on paper/text first — cheap to fix mistakes here, expensive after real data exists.

### Step 9 — Design the code layer (top-down)
1. **Data models** — plain interfaces matching each table's shape.
2. **Repository interfaces** — `IUserRepository`, `IBillRepository` — define *what* operations are needed, no SQL yet.
3. **Business logic classes** — pure logic, zero DB dependency (e.g. `BillSplitter`), fully testable with no setup.
4. **Service layer** — combines repositories + business logic, receives dependencies via constructor (this is where DI happens).
5. **Concrete repository implementations** — the only place actual SQL lives (`PostgresBillRepository implements IBillRepository`).
6. **Controllers/handlers** — thin: parse request → call service → send response. No business logic or SQL here.
7. **Composition root** — one file that creates real instances and wires everything together.

### Step 10 — Sanity-check against SOLID + DI
- Does each class do **one job**? *(Single Responsibility)*
- Do services depend on **interfaces**, not concrete DB classes? *(Dependency Inversion)*
- Can the business logic be **tested** without a real database? *(DI payoff)*
- Would a new feature mean editing many files, or adding one new file? *(Open/Closed)*

### The condensed checklist (the one to actually remember)

```
1. Nouns → tables. Verbs → relationships/actions.
2. Table or column? → "does it repeat / have its own identity?"
3. Relationship type? → one-to-one / one-to-many / many-to-many
4. Primary key + foreign keys for every table
5. Correct types + constraints (NOT NULL, UNIQUE, CHECK)
6. Delete behavior (CASCADE / SET NULL / RESTRICT)
7. Sketch schema before SQL
8. Interfaces → Business logic → Services (DI) → Repositories → Controllers
9. Composition root wires it all together
10. Check: one job per class, depend on interfaces, testable without a DB
```

---

## Worked Example: Bill-Splitting App

A full, real example applying every concept above.

### Requirements
Users have friends. A user creates a bill with items. The bill gets split among friends. Bills are stored in a database. Friends can comment on a bill.

### Database schema

```sql
-- Users
CREATE TABLE users (
  user_id INT PRIMARY KEY AUTO_INCREMENT,
  name VARCHAR(100) NOT NULL,
  email VARCHAR(255) UNIQUE NOT NULL,
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Friendships (many-to-many, self-referencing)
CREATE TABLE friendships (
  user_id INT,
  friend_id INT,
  status VARCHAR(20) DEFAULT 'accepted',
  PRIMARY KEY (user_id, friend_id),
  FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
  FOREIGN KEY (friend_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- Bills
CREATE TABLE bills (
  bill_id INT PRIMARY KEY AUTO_INCREMENT,
  title VARCHAR(255) NOT NULL,
  created_by INT NOT NULL,
  total_amount DECIMAL(10,2) NOT NULL,
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (created_by) REFERENCES users(user_id)
);

-- Bill items (a bill can have many items)
CREATE TABLE bill_items (
  item_id INT PRIMARY KEY AUTO_INCREMENT,
  bill_id INT NOT NULL,
  name VARCHAR(255) NOT NULL,
  price DECIMAL(10,2) NOT NULL,
  FOREIGN KEY (bill_id) REFERENCES bills(bill_id) ON DELETE CASCADE
);

-- Bill splits (who owes what)
CREATE TABLE bill_splits (
  split_id INT PRIMARY KEY AUTO_INCREMENT,
  bill_id INT NOT NULL,
  user_id INT NOT NULL,
  amount_owed DECIMAL(10,2) NOT NULL,
  is_settled BOOLEAN DEFAULT FALSE,
  FOREIGN KEY (bill_id) REFERENCES bills(bill_id) ON DELETE CASCADE,
  FOREIGN KEY (user_id) REFERENCES users(user_id)
);

-- Comments (a bill can have many comments, a user writes many comments)
CREATE TABLE bill_comments (
  comment_id INT PRIMARY KEY AUTO_INCREMENT,
  bill_id INT NOT NULL,
  user_id INT NOT NULL,
  comment_text TEXT NOT NULL,
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (bill_id) REFERENCES bills(bill_id) ON DELETE CASCADE,
  FOREIGN KEY (user_id) REFERENCES users(user_id)
);
```

### Code architecture

```
Controller (HTTP layer — thin, no logic)
      ↓ calls
BillService (business logic — receives repos via constructor = DI)
      ↓ calls
IBillRepository (interface/contract — no SQL here)
      ↑ implemented by
PostgresBillRepository (the ONLY place with actual SQL)
      ↓ talks to
Database (bills, bill_items, bill_splits, users, friendships, bill_comments)
```

```typescript
// 1. Data model
interface Bill {
  billId: number;
  title: string;
  createdBy: number;
  totalAmount: number;
  items: BillItem[];
  splits: BillSplit[];
}

// 2. Repository interface (contract, no SQL)
interface IBillRepository {
  createBill(bill: Omit<Bill, "billId">): Promise<Bill>;
  findById(billId: number): Promise<Bill | null>;
}

// 3. Pure business logic (zero dependencies, fully testable)
class BillSplitter {
  splitEvenly(totalAmount: number, participantIds: number[]) {
    const share = Math.round((totalAmount / participantIds.length) * 100) / 100;
    return participantIds.map((userId) => ({ userId, amount: share }));
  }
}

// 4. Service layer (DI happens here)
class BillService {
  constructor(
    private billRepo: IBillRepository,
    private splitter: BillSplitter
  ) {}

  async createBillAndSplit(title, createdBy, items, participantIds) {
    const totalAmount = items.reduce((sum, i) => sum + i.price, 0);
    const shares = this.splitter.splitEvenly(totalAmount, participantIds);
    return this.billRepo.createBill({ title, createdBy, totalAmount, items, splits: shares });
  }
}

// 5. Concrete implementation (only place with real SQL)
class PostgresBillRepository implements IBillRepository {
  constructor(private db: Pool) {}
  async createBill(bill) { /* actual SQL INSERT statements */ }
  async findById(billId) { /* actual SQL SELECT statements */ }
}

// 6. Composition root — wires everything together
const dbPool = new Pool({ connectionString: process.env.DATABASE_URL });
const billRepo = new PostgresBillRepository(dbPool);
const billService = new BillService(billRepo, new BillSplitter());

// 7. Thin controller
async function createBillHandler(billService, req, res) {
  const bill = await billService.createBillAndSplit(
    req.body.title, req.body.createdBy, req.body.items, req.body.participantIds
  );
  res.status(201).json(bill);
}
```

### Why this pays off

**Testing the split math — instantly, no DB:**
```typescript
const result = new BillSplitter().splitEvenly(300, [1, 2, 3]);
// [{userId:1, amount:100}, {userId:2, amount:100}, {userId:3, amount:100}]
```

**Testing the service — with a fake repository, no real DB:**
```typescript
const fakeBillRepo: IBillRepository = {
  createBill: async (bill) => ({ ...bill, billId: 1 }),
  findById: async () => null,
};
const service = new BillService(fakeBillRepo, new BillSplitter());
const bill = await service.createBillAndSplit("Dinner", 1, [{name:"Pizza", price:300}], [1,2,3]);
// verified without ever touching Postgres
```

---

## The One-Sentence Summary of Everything

> Structure your database so each fact lives in exactly one place with clear relationships, and structure your code so each class does one job and receives what it needs from outside — that way, when requirements change, you only ever have to edit the one place that actually owns that responsibility.
