# Bills of materials

| File | Board |
|---|---|
| [ismus-one.csv](ismus-one.csv) | ISMus One |
| [ismus-pro.csv](ismus-pro.csv) | ISMus Pro |

Columns:

| Column | Meaning |
|---|---|
| `ref` | Reference designator |
| `part` | Part description |
| `qty` | Quantity |
| `supplier` | Turkish supplier, or `TODO(verify)` |
| `url` | Product page |
| `price_try` | Unit price in TRY, VAT included |
| `price_date` | Date the price was checked (YYYY-MM-DD) |
| `notes` | Anything else; "Estimate" means not priced from a listing |

Only Turkish suppliers are allowed because importing parts is not possible
for the maintainers. Validate the files with:

```sh
python tools/bom_check.py            # format checks
python tools/bom_check.py --links    # also checks that URLs respond
```
